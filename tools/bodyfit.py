#!/usr/bin/env python3
"""Search driver: rewrite one function's body, compile its unit with the real wrapper, keep what is byte-identical.

    tools/bodyfit.py [-j N] [--apply] [--rules a,b] [--tsv MISSES.tsv] FILE_OR_DIR...
    tools/bodyfit.py --stats FILE_OR_DIR...      count candidate sites per rule, no compiling

A rule is a generator fn(tree) -> (site, new_tree) over a function parsed into a statement tree. For each
function the rules run in order; the first candidate whose function bytes are identical (tools/match.sh with
MATCH_SRC) and whose compile adds no warning is adopted, and the function restarts until nothing changes.
Every miss is appended to the --tsv file with its first differing instruction. At most 6 workers run.
"""

import argparse
import collections
import concurrent.futures as cf
import copy
import glob
import os
import re
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

# ---- statement tree


class ParseError(Exception):
    pass


def match_close(s, i, op, cl):
    """index of the bracket closing the one at s[i]; skips strings, chars, comments."""
    d = 0
    n = len(s)
    while i < n:
        c = s[i]
        if c == "/" and s[i : i + 2] == "/*":
            i = s.index("*/", i + 2) + 2
            continue
        if c == "/" and s[i : i + 2] == "//":
            i = s.index("\n", i)
            continue
        if c in "\"'":
            q = c
            i += 1
            while s[i] != q:
                i += 2 if s[i] == "\\" else 1
            i += 1
            continue
        if c == op:
            d += 1
        elif c == cl:
            d -= 1
            if d == 0:
                return i
        i += 1
    raise ParseError("unbalanced " + op)


IDENT = re.compile(r"[A-Za-z_]\w*")


class P:
    def __init__(self, s):
        self.s = s
        self.i = 0
        self.nord = 0

    def ws(self):
        """skip whitespace; return comments seen."""
        s = self.s
        out = []
        self.lastblank = False
        while self.i < len(s):
            if s[self.i].isspace():
                j = self.i
                while j < len(s) and s[j].isspace():
                    j += 1
                if not out and s[self.i : j].count("\n") >= 2:
                    self.lastblank = True
                self.i = j
            elif s.startswith("/*", self.i):
                j = s.index("*/", self.i + 2) + 2
                out.append(s[self.i : j])
                self.i = j
            elif s.startswith("//", self.i):
                j = s.find("\n", self.i)
                j = len(s) if j < 0 else j
                out.append(s[self.i : j])
                self.i = j
            else:
                break
        return out

    def trail(self):
        m = re.compile(r"[ \t]*(/\*.*?\*/|//[^\n]*)").match(self.s, self.i)
        if m:
            self.i = m.end()
            return m.group(1)
        return None

    def kw(self, w):
        m = IDENT.match(self.s, self.i)
        return m is not None and m.group(0) == w

    def paren(self):
        s = self.s
        assert s[self.i] == "("
        j = match_close(s, self.i, "(", ")")
        t = s[self.i + 1 : j]
        self.i = j + 1
        return t

    def body(self):
        """a statement used as a body -> list of nodes."""
        self.ws()
        self.lastblank = False
        if self.s[self.i] == "{":
            return self.block()
        n = self.stmt()
        return [n]

    def block(self):
        s = self.s
        assert s[self.i] == "{"
        self.i += 1
        out = []
        while True:
            pre = self.ws()
            if self.i >= len(s):
                raise ParseError("eof in block")
            if s[self.i] == "}":
                self.i += 1
                if pre:  # comments before the closing brace
                    out.append(
                        {
                            "k": "simple",
                            "text": "",
                            "pre": pre,
                            "trail": None,
                            "empty": True,
                        }
                    )
                return out
            blank = self.lastblank
            n = self.stmt(pre)
            n["blank"] = blank
            out.append(n)

    def stmt(self, pre=None):
        s = self.s
        if pre is None:
            pre = self.ws()
        if self.i >= len(s):
            raise ParseError("eof")
        c = s[self.i]
        n = {"pre": pre, "trail": None, "ord": self.nord}
        self.nord += 1
        if c == "#":
            raise ParseError("preprocessor")
        if c == "{":
            n["k"] = "block"
            n["body"] = self.block()
            n["trail"] = self.trail()
            return n
        if c == ";":
            self.i += 1
            n.update(k="simple", text="")
            return n
        m = IDENT.match(s, self.i)
        w = m.group(0) if m else ""
        if w == "if":
            self.i += 2
            self.ws()
            n["k"] = "if"
            n["cond"] = self.paren()
            n["then"] = self.body()
            n["els"] = None
            j = self.i
            self.ws()
            if self.kw("else"):
                self.i += 4
                n["els"] = self.body()
            else:
                self.i = j
            return n
        if w in ("while", "for", "switch"):
            self.i += len(w)
            self.ws()
            n["k"] = w
            n["cond"] = self.paren()
            n["body"] = self.body()
            return n
        if w == "do":
            self.i += 2
            n["k"] = "do"
            n["body"] = self.body()
            self.ws()
            if not self.kw("while"):
                raise ParseError("do without while")
            self.i += 5
            self.ws()
            n["cond"] = self.paren()
            self.ws()
            if s[self.i] != ";":
                raise ParseError("do-while no ;")
            self.i += 1
            n["trail"] = self.trail()
            return n
        if w in ("case", "default"):
            j = self.i
            d = 0
            while True:
                ch = s[j]
                if ch in "([":
                    d += 1
                elif ch in ")]":
                    d -= 1
                elif ch == ":" and d == 0 and s[j + 1 : j + 2] != ":":
                    break
                j += 1
            n.update(k="case", text=s[self.i : j + 1])
            self.i = j + 1
            n["trail"] = self.trail()
            return n
        if m and w not in ("return", "goto", "break", "continue", "else"):
            j = m.end()
            while s[j] in " \t":
                j += 1
            if s[j] == ":" and s[j + 1 : j + 2] != ":" and w not in ("default",):
                n.update(k="label", name=w)
                self.i = j + 1
                n["trail"] = self.trail()
                return n
        # simple statement up to ; at depth 0
        j = self.i
        d = 0
        while True:
            if j >= len(s):
                raise ParseError("eof in simple")
            ch = s[j]
            if ch == "/" and s.startswith("/*", j):
                j = s.index("*/", j + 2) + 2
                continue
            if ch in "\"'":
                q = ch
                j += 1
                while s[j] != q:
                    j += 2 if s[j] == "\\" else 1
                j += 1
                continue
            if ch in "([{":
                d += 1
            elif ch in ")]}":
                d -= 1
                if d < 0:
                    raise ParseError("stray close")
            elif ch == ";" and d == 0:
                break
            j += 1
        n.update(k="simple", text=s[self.i : j + 1])
        self.i = j + 1
        n["trail"] = self.trail()
        return n


def parse_function(text):
    """split a function text (comments + MATCH header ... closing brace) -> (head, body_nodes, tail)."""
    m = re.search(r"^MATCH [^\n]*?\)\s*\{\s*$", text, re.M)
    if not m:
        raise ParseError("no header")
    head = text[: m.end()]
    rest = text[m.end() :]
    k = rest.rstrip().rfind("}")
    inner = rest[:k]
    tail = rest[k:]
    p = P("{" + inner + "}")
    body = p.block()
    p.ws()
    if p.i != len(p.s):
        raise ParseError("trailing")
    return head, body, tail


def render_list(nodes, ind, out):
    for n in nodes:
        render(n, ind, out)


def _pre(n, ind, out):
    for c in n.get("pre") or []:
        for ln in c.split("\n"):
            out.append(
                " " * ind + ln.strip()
                if not ln.startswith(" ")
                else " " * ind + ln.strip()
            )


def _tr(n):
    return " " + n["trail"] if n.get("trail") else ""


def _arm(nodes, ind, out):
    render_list(nodes, ind + 4, out)


def render(n, ind, out):
    sp = " " * ind
    if n.get("blank") and out and not out[-1].endswith("{"):
        out.append("")
    _pre(n, ind + (4 if n["k"] == "case" else 0), out)
    k = n["k"]
    if k == "simple":
        if n.get("empty"):
            return
        t = n["text"]
        lines = t.split("\n")
        out.append(sp + lines[0] + ("" if len(lines) == 1 else ""))
        for ln in lines[1:]:
            out.append(ln)
        if n.get("trail"):
            out[-1] += _tr(n)
    elif k == "label":
        out.append(n["name"] + ":" + _tr(n))
    elif k == "case":
        out.append(" " * max(ind - 0, 0) + n["text"] + _tr(n))
    elif k == "block":
        out.append(sp + "{")
        _arm(n["body"], ind, out)
        out.append(sp + "}" + _tr(n))
    elif k == "if":
        _render_if(n, ind, out, "if")
    elif k in ("while", "for", "switch"):
        out.append(sp + k + " (" + n["cond"] + ") {")
        _arm(n["body"], ind, out)
        out.append(sp + "}")
    elif k == "do":
        out.append(sp + "do {")
        _arm(n["body"], ind, out)
        out.append(sp + "} while (" + n["cond"] + ");" + _tr(n))
    else:
        raise ValueError(k)


def _render_if(n, ind, out, lead):
    sp = " " * ind
    out.append(sp + lead + " (" + n["cond"] + ") {")
    _arm(n["then"], ind, out)
    e = n["els"]
    if e is None:
        out.append(sp + "}")
    elif len(e) == 1 and e[0]["k"] == "if" and not e[0].get("pre"):
        out.append(
            sp + "} else ",
        ) if False else None
        # `} else if (...) {` chain
        tmp = []
        _render_if(e[0], ind, tmp, "if")
        tmp[0] = sp + "} else " + tmp[0].lstrip()
        out.extend(tmp)
    else:
        out.append(sp + "} else {")
        _arm(e, ind, out)
        out.append(sp + "}")


def render_function(head, body, tail):
    out = []
    render_list(body, 4, out)
    # labels sit at column 0 in the source; case labels at one indent less than the body
    return head + "\n" + "\n".join(out) + "\n" + tail


def canon(t):
    """whitespace/brace-insensitive form for round-trip checks."""
    return re.sub(r"[\s{}]+", "", t)


def walk(nodes, anc=()):
    """yield (list, index, node, ancestors) where ancestors is a tuple of (node, arm_name) outermost first."""
    for i, n in enumerate(list(nodes)):
        yield nodes, i, n, anc
        k = n["k"]
        if k == "if":
            yield from walk(n["then"], anc + ((n, "then"),))
            if n["els"] is not None:
                yield from walk(n["els"], anc + ((n, "els"),))
        elif k in ("while", "for", "switch", "do", "block"):
            yield from walk(n["body"], anc + ((n, "body"),))


GOTO = re.compile(r"^goto\s+(\w+);$")


def goto_of(n):
    if n["k"] == "simple":
        m = GOTO.match(n["text"].strip())
        if m:
            return m.group(1)
    return None


def simple(text, pre=None):
    return {"k": "simple", "text": text, "pre": pre or [], "trail": None}


def clone(x):
    return copy.deepcopy(x)


# ---- rules

RULES = []
HELPER_RULES = {"fake_drop", "reg_plain", "helper_combo"}
GOTO_RULES = {"goto_jump", "goto_skip", "goto_loop", "goto_tail"}


def rule(f):
    RULES.append((f.__name__[2:], f))
    return f


def mk(cur, body):
    return (cur[0], body, cur[2])


def nth(body, idx):
    return list(walk(body))[idx]


# ---------------------------------------------------------------- cleanup shared by the goto rules
TERM = re.compile(r"^(return\b|goto\b|break;|continue;)")


def used_labels(body):
    return {goto_of(n) for _, _, n, _ in walk(body) if goto_of(n)}


def cleanup(body):
    """drop labels nobody jumps to and straight-line code after an unconditional jump."""
    used = used_labels(body)
    changed = True
    while changed:
        changed = False
        for lst, _i, n, _anc in list(walk(body)):
            if n["k"] == "label" and n["name"] not in used:
                lst.remove(n)
                changed = True
                break
        if changed:
            continue
        for lst, i, n, _anc in list(walk(body)):
            if n["k"] == "simple" and TERM.match(n["text"].strip()):
                j = i + 1
                dead = []
                while j < len(lst) and lst[j]["k"] in (
                    "simple",
                    "if",
                    "while",
                    "for",
                    "do",
                    "switch",
                    "block",
                ):
                    if (
                        lst[j]["k"] == "simple"
                        and re.match(
                            r"^(FAKE_|[A-Za-z_][\w \*]*\s+\w+(\[.*\])?;$)",
                            lst[j]["text"].strip(),
                        )
                        and False
                    ):
                        break
                    dead.append(lst[j])
                    j += 1
                if dead:
                    for d in dead:
                        lst.remove(d)
                    changed = True
                    break
        used = used_labels(body)
    return body


def negate(c):
    c = c.strip()

    # strip a redundant outer pair
    def outer(c):
        if c.startswith("(") and c.endswith(")"):
            d = 0
            for k, ch in enumerate(c):
                d += ch == "("
                d -= ch == ")"
                if d == 0 and k < len(c) - 1:
                    return False
            return True
        return False

    while outer(c):
        c = c[1:-1].strip()
    # top-level operators
    d = 0
    ops = []
    k = 0
    while k < len(c):
        ch = c[k]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif d == 0:
            two = c[k : k + 2]
            if two in (
                "&&",
                "||",
                "<<",
                ">>",
                "->",
                "++",
                "--",
                "+=",
                "-=",
                "*=",
                "/=",
                "|=",
                "&=",
                "^=",
            ):
                ops.append((two, k))
                k += 2
                continue
            if two in ("==", "!=", "<=", ">="):
                ops.append((two, k))
                k += 2
                continue
            if ch in "<>?:=," or (ch == "!" and k == 0):
                ops.append((ch, k))
        k += 1
    kinds = [o for o, _ in ops]
    if any(o in ("&&", "||", "?", ":", "=", ",") for o in kinds):
        return "!(" + c + ")"
    rel = [(o, p) for o, p in ops if o in ("==", "!=", "<=", ">=", "<", ">")]
    if len(rel) == 1 and not any(o == "!" for o in kinds):
        o, p = rel[0]
        flip = {"==": "!=", "!=": "==", "<": ">=", ">": "<=", "<=": ">", ">=": "<"}[o]
        return c[:p] + flip + c[p + len(o) :]
    if c.startswith("!") and not any(
        o in ("==", "!=", "<", ">", "<=", ">=") for o in kinds
    ):
        r = c[1:].strip()
        return r[1:-1] if outer(r) else r
    if re.match(r"^[\w.\->\[\]]+(\(.*\))?$", c) and not kinds:
        return "!" + c
    return "!(" + c + ")"


# ---------------------------------------------------------------- helpers
FK = re.compile(r"^FAKE_(BARRIER|ORDER_FENCE|USE|OPAQUE|CLOBBER|STACK_PADS)\b")
FREG = re.compile(r'^FAKE_REG\((.+?),\s*(\w+),\s*"(\w+)"\)(.*);$', re.S)


def fake_nodes(body, pat):
    return [
        (k, n)
        for k, (lst, i, n, a) in enumerate(walk(body))
        if n["k"] == "simple" and pat.match(n["text"].strip())
    ]


@rule
def r_fake_drop(cur):
    body = cur[1]
    ks = fake_nodes(body, FK)
    for k, n in ks:
        nb = clone(body)
        lst, i, _, _ = nth(nb, k)
        del lst[i]
        yield "drop " + n["text"].strip()[:48], mk(cur, nb)
    if len(ks) > 1:
        nb = clone(body)
        for k, _ in reversed(ks):
            lst, i, _, _ = nth(nb, k)
            del lst[i]
        yield f"drop-all({len(ks)})", mk(cur, nb)


def _reg_plain(n, register):
    m = FREG.match(n["text"].strip())
    typ, name, reg, rest = m.groups()
    n["text"] = (
        ("register " if register else "") + typ.strip() + " " + name + rest + ";"
    )
    n["trail"] = None
    n["pre"] = [c for c in n["pre"] if "FAKE" not in c]


@rule
def r_reg_plain(cur):
    body = cur[1]
    ks = fake_nodes(body, FREG)
    for register in (False, True):
        for k, n in ks:
            nb = clone(body)
            _reg_plain(nth(nb, k)[2], register)
            yield (
                ("register " if register else "plain ")
                + FREG.match(n["text"].strip()).group(2),
                mk(cur, nb),
            )
        if len(ks) > 1:
            nb = clone(body)
            for k, _ in ks:
                _reg_plain(nth(nb, k)[2], register)
            yield (
                ("register " if register else "plain ") + f"all({len(ks)})",
                mk(cur, nb),
            )


# ---------------------------------------------------------------- goto -> break / continue
def pos_map(body):
    return {id(n): (lst, i, a) for lst, i, n, a in walk(body)}


def all_gotos(body):
    out = []
    for k, (_lst, _i, n, _a) in enumerate(walk(body)):
        g = goto_of(n)
        if g:
            out.append((k, g))
    return out


def label_pos(body):
    return {n["name"]: (lst, i, a) for lst, i, n, a in walk(body) if n["k"] == "label"}


def jump_action(body, k):
    lst, i, n, anc = nth(body, k)
    g = goto_of(n)
    lp = label_pos(body)
    if g not in lp:
        return None
    ll, li, lanc = lp[g]
    pm = pos_map(body)
    brk = cont = None
    for a, _arm in reversed(anc):
        if a["k"] in ("while", "for", "do", "switch") and brk is None:
            brk = a
        if a["k"] in ("while", "for", "do") and cont is None:
            cont = a
    if brk is not None:
        pl, pi, _ = pm[id(brk)]
        if pl is ll and pi == li - 1:
            return "break;"
    if cont is not None and ll is cont["body"] and li == len(ll) - 1:
        return "continue;"
    return None


@rule
def r_goto_jump(cur):
    body = cur[1]
    gs = all_gotos(body)
    by = {}
    for k, g in gs:
        a = jump_action(body, k)
        if a:
            by.setdefault(g, []).append((k, a))
    for g, ks in by.items():

        def apply(sel):
            nb = clone(body)
            for k, a in sel:
                n = nth(nb, k)[2]
                n["text"] = a
            return cleanup(nb)

        yield f"{g} x{len(ks)} all", mk(cur, apply(ks))
        if len(ks) > 1:
            for k, a in ks:
                yield f"{g} one@{k}", mk(cur, apply([(k, a)]))


# ---------------------------------------------------------------- forward goto -> if/else
def skip_transform(nb, k):
    """rewrite goto #k (walk index in nb) as structured flow; returns True on success."""
    nodes = list(walk(nb))
    lst, i, n, anc = nodes[k]
    g = goto_of(n)
    lp = label_pos(nb)
    if g not in lp:
        return False
    LL, li, _ = lp[g]
    if i != len(lst) - 1:
        return False
    pm = pos_map(nb)
    steps = []
    for a, arm in reversed(anc):
        if a["k"] != "if":
            return False
        plst, pi, _ = pm[id(a)]
        steps.append((a, arm, plst, pi))
        if plst is LL:
            break
    else:
        return False
    if not steps or steps[-1][2] is not LL or li <= steps[-1][3]:
        return False
    # an empty tail at every level and nothing before the label = redundant goto
    plans = []
    for j, (a, arm, plst, pi) in enumerate(steps):
        top = j == len(steps) - 1
        R = plst[pi + 1 : li] if top else plst[pi + 1 :]
        plans.append((a, arm, plst, pi, R, top))
    # first level: negation form when the then-arm is only the goto
    first = True
    for a, arm, plst, pi, R, top in plans:
        if R:
            if arm != "then" or a["els"] is not None:
                if first and arm == "els" and False:
                    pass
                return False
            if first and len(a["then"]) == 1 and a["then"][0] is n:
                a["cond"] = negate(a["cond"])
                a["then"] = list(R)
            else:
                a["els"] = list(R)
            if top:
                del plst[pi + 1 : li]
            else:
                del plst[pi + 1 :]
        first = False
    # remove the goto itself (unless the negation form already consumed the then-arm)
    if n in lst:
        lst.remove(n)
        if not lst and plans[0][0]["els"] is None and not plans[0][4]:
            return False
    return True


@rule
def r_goto_skip(cur):
    body = cur[1]
    seen = {}
    for k, g in all_gotos(body):
        nb = clone(body)
        if skip_transform(nb, k):
            yield f"{g}@{k}", mk(cur, cleanup(nb))
            seen[g] = seen.get(g, 0) + 1


# ---------------------------------------------------------------- backward goto -> loops
@rule
def r_goto_loop(cur):
    body = cur[1]
    gs = all_gotos(body)
    cnt = {}
    for _, g in gs:
        cnt[g] = cnt.get(g, 0) + 1
    for lbl, (LL, li, _) in label_pos(body).items():
        if cnt.get(lbl) != 1:
            continue
        k = [k for k, g in gs if g == lbl][0]
        G = nth(body, k)[2]
        # (a) L: S; if (c) goto L;
        for j in range(li + 1, len(LL)):
            n = LL[j]
            if (
                n["k"] == "if"
                and n["els"] is None
                and len(n["then"]) == 1
                and n["then"][0] is G
            ):
                if j > li + 1:
                    yield f"{lbl} do-while", _build(cur, body, k, lbl, "do")
            if n is G and j > li + 1:
                yield f"{lbl} for-ever", _build(cur, body, k, lbl, "forever")
        # (b) L: if (c) { S; goto L; }
        if li + 1 < len(LL):
            n = LL[li + 1]
            if (
                n["k"] == "if"
                and n["els"] is None
                and n["then"]
                and n["then"][-1] is G
                and len(n["then"]) > 1
            ):
                yield f"{lbl} while", _build(cur, body, k, lbl, "while")
        # (d) L: if (c) goto E; S; goto L; E:
        if li + 1 < len(LL):
            n = LL[li + 1]
            if n["k"] == "if" and n["els"] is None and len(n["then"]) == 1:
                e = goto_of(n["then"][0])
                if e and e in label_pos(body) and e != lbl:
                    EL, ei, _ = label_pos(body)[e]
                    if EL is LL and ei > li and cnt.get(e) == 1 and LL[ei - 1] is G:
                        yield (
                            f"{lbl} while-exit",
                            _build(cur, body, k, lbl, "whileexit", e),
                        )


def _build(cur, body, k, lbl, form, exitlbl=None):
    nb = clone(body)
    nodes = list(walk(nb))
    G = nodes[k][2]
    LL, li, _ = label_pos(nb)[lbl]
    if form == "do":
        j = [
            x
            for x in range(li + 1, len(LL))
            if LL[x]["k"] == "if" and LL[x]["then"] and LL[x]["then"][0] is G
        ][0]
        IF = LL[j]
        loop = {
            "k": "do",
            "body": LL[li + 1 : j],
            "cond": IF["cond"],
            "pre": LL[li]["pre"],
            "trail": None,
        }
        LL[li : j + 1] = [loop]
    elif form == "forever":
        j = [x for x in range(li + 1, len(LL)) if LL[x] is G][0]
        loop = {
            "k": "for",
            "cond": ";;",
            "body": LL[li + 1 : j],
            "pre": LL[li]["pre"],
            "trail": None,
        }
        LL[li : j + 1] = [loop]
    elif form == "while":
        IF = LL[li + 1]
        loop = {
            "k": "while",
            "cond": IF["cond"],
            "body": IF["then"][:-1],
            "pre": LL[li]["pre"],
            "trail": None,
        }
        LL[li : li + 2] = [loop]
    elif form == "whileexit":
        IF = LL[li + 1]
        ei = [
            x
            for x in range(len(LL))
            if LL[x]["k"] == "label" and LL[x]["name"] == exitlbl
        ][0]
        gi = ei - 1
        loop = {
            "k": "while",
            "cond": negate(IF["cond"]),
            "body": LL[li + 2 : gi],
            "pre": LL[li]["pre"],
            "trail": None,
        }
        LL[li : ei + 1] = [loop]
    return mk(cur, cleanup(nb))


# ---------------------------------------------------------------- `v = e; return v;` -> `return e;`
DECL = re.compile(r"^(?:register\s+)?[A-Za-z_][\w ]*[\s\*](\w+)(?:\[\w*\])?;$")


def uses(body, name, skip=None):
    pat = re.compile(r"\b" + re.escape(name) + r"\b")
    t = 0
    for _lst, _i, n, _a in walk(body):
        if n is skip:
            continue
        for f in ("text", "cond"):
            if n.get(f):
                t += len(pat.findall(n[f]))
    return t


@rule
def r_retcollapse(cur):
    body = cur[1]
    decls = {}
    for _lst, _i, n, a in walk(body):
        if n["k"] == "simple" and not a:
            m = DECL.match(n["text"].strip())
            if m and not re.match(
                r"^(return|goto|break|continue|else)\b", n["text"].strip()
            ):
                decls[m.group(1)] = n
    for k, (lst, i, n, _a) in enumerate(walk(body)):
        if n["k"] != "simple" or i + 1 >= len(lst) or lst[i + 1]["k"] != "simple":
            continue
        m = re.match(r"^(\w+)\s*=(?!=)\s*(.+);$", n["text"].strip(), re.S)
        r = re.match(r"^return\s*\(?\s*(\w+)\s*\)?;$", lst[i + 1]["text"].strip())
        if not (m and r and m.group(1) == r.group(1) and m.group(1) in decls):
            continue
        nb = clone(body)
        l2, i2, n2, a2 = nth(nb, k)
        l2[i2 : i2 + 2] = [
            dict(
                simple("return " + m.group(2) + ";", n2["pre"]),
                ord=n2.get("ord"),
                trail=l2[i2 + 1].get("trail"),
                blank=n2.get("blank"),
            )
        ]
        for l3, _i3, n3, a3 in list(walk(nb)):
            if n3["k"] == "simple" and not a3:
                d = DECL.match(n3["text"].strip())
                if (
                    d
                    and d.group(1) == m.group(1)
                    and uses(nb, m.group(1), n3) == 0
                    and "," not in n3["text"]
                ):
                    l3.remove(n3)
                    break
        yield f"{m.group(1)} @{k}", mk(cur, nb)


# ---------------------------------------------------------------- helpers removed together
HELPER_STMT = re.compile(
    r"^FAKE_(REG|OPAQUE|USE|CLOBBER|BARRIER|ORDER_FENCE|STACK_PADS)\b"
)
LOCAL = re.compile(r"^(u8|s8|u16|s16|u32|s32)\s+(\w+)(\s*=\s*[^;]*)?;$")
INTS = ("s32", "u32", "u8", "s8", "u16", "s16")


def nhelpers(body):
    return sum(
        1
        for _l, _i, n, _a in walk(body)
        if n["k"] == "simple" and HELPER_STMT.match(n["text"].strip())
    )


def _remove(lst, node):
    for idx, x in enumerate(lst):
        if x is node:
            del lst[idx]
            return


def _decl_run(body):
    """The leading top-level statements that declare locals."""
    run = []
    for n in body:
        t = n["text"].strip() if n["k"] == "simple" else ""
        if (
            n["k"] == "simple"
            and t
            and not re.match(r"(return|goto|break|continue)\b", t)
            and (DECL.match(t) or LOCAL.match(t))
        ):
            run.append(n)
        else:
            break
    return run


def _texts(body, ks):
    walked = list(walk(body))
    return [walked[k][2]["text"].strip() for k in ks]


@rule
def r_helper_combo(cur):
    """Drop every helper of the function, then try forms that stand in for them, then keep one or two helpers."""
    body = cur[1]
    hs = [
        k
        for k, (_l, _i, n, _a) in enumerate(walk(body))
        if n["k"] == "simple" and HELPER_STMT.match(n["text"].strip())
    ]
    if not hs:
        return

    def build(keep, register=False):
        nb = clone(body)
        walked = list(walk(nb))
        for k in reversed(hs):
            lst, _i, n, _a = walked[k]
            if k in keep:
                continue
            if FREG.match(n["text"].strip()):
                _reg_plain(n, register)
            else:
                _remove(lst, n)
        return nb

    yield "none plain", mk(cur, build(set()))
    if any(FREG.match(t) for t in _texts(body, hs)):
        yield "none register", mk(cur, build(set(), True))
    base = build(set())
    run = _decl_run(base)
    for j in range(len(run) - 1):
        nb = clone(base)
        r = _decl_run(nb)
        a, b = r[j], r[j + 1]
        ia = next(x for x, n in enumerate(nb) if n is a)
        nb[ia], nb[ia + 1] = b, a
        b["blank"], a["blank"] = a.get("blank"), b.get("blank")
        yield f"swap decls {j}", mk(cur, nb)
    for j, d in enumerate(run):
        m = LOCAL.match(d["text"].strip())
        if not m:
            continue
        for t in INTS:
            if t == m.group(1):
                continue
            nb = clone(base)
            n = _decl_run(nb)[j]
            n["text"] = f"{t} {m.group(2)}{m.group(3) or ''};"
            yield f"type {m.group(2)} {m.group(1)}->{t}", mk(cur, nb)
    if len(hs) >= 2:
        for k in hs:
            yield f"keep {k}", mk(cur, build({k}))
    if 3 <= len(hs) <= 8:
        for x in range(len(hs)):
            for y in range(x + 1, len(hs)):
                yield f"keep {hs[x]},{hs[y]}", mk(cur, build({hs[x], hs[y]}))


# ---------------------------------------------------------------- goto to a short return tail
def _drop_dead_decl(nb, name):
    for lst, _i, n, a in list(walk(nb)):
        if n["k"] == "simple" and not a:
            d = DECL.match(n["text"].strip())
            if (
                d
                and d.group(1) == name
                and uses(nb, name, n) == 0
                and "," not in n["text"]
            ):
                lst.remove(n)
                return


def _subst(expr, name, value):
    if not re.match(r"^[\w.\->\[\]]+(\(.*\))?$", value.strip(), re.S):
        value = "(" + value.strip() + ")"
    return re.sub(r"\b" + re.escape(name) + r"\b", lambda _m: value.strip(), expr)


@rule
def r_goto_tail(cur):
    body = cur[1]
    gs = all_gotos(body)
    for lbl, (LL, li, _anc) in label_pos(body).items():
        T = []
        j = li + 1
        while j < len(LL) and LL[j]["k"] == "simple" and len(T) < 4:
            T.append(LL[j])
            j += 1
        if not T or not re.match(r"^return\b", T[-1]["text"].strip()):
            continue
        if any(
            re.match(r"^(goto|break|continue)\b", t["text"].strip()) for t in T[:-1]
        ):
            continue
        ks = [k for k, g in gs if g == lbl]
        if not ks:
            continue
        nb = clone(body)
        for k in reversed(ks):
            lst, i, n, _a = nth(nb, k)
            copies = [clone(t) for t in T]
            copies[0]["pre"] = n["pre"] + copies[0]["pre"]
            lst[i : i + 1] = copies
        yield f"{lbl} copy x{len(ks)}", mk(cur, cleanup(nb))
        rm = re.match(r"^return\s+(.*);$", T[-1]["text"].strip(), re.S)
        if len(T) == 1 and rm:
            nb = clone(body)
            did, names = 0, set()
            for k in reversed(ks):
                lst, i, n, _a = nth(nb, k)
                if i == 0 or lst[i - 1]["k"] != "simple":
                    continue
                am = re.match(
                    r"^(\w+)\s*=(?!=)\s*(.+);$", lst[i - 1]["text"].strip(), re.S
                )
                if (
                    am
                    and len(re.findall(r"\b" + am.group(1) + r"\b", rm.group(1))) == 1
                ):
                    expr = _subst(rm.group(1), am.group(1), am.group(2))
                    keep = dict(lst[i - 1], text="return " + expr + ";")
                    lst[i - 1 : i + 1] = [keep]
                    names.add(am.group(1))
                    did += 1
            if did:
                for nm in names:
                    _drop_dead_decl(nb, nm)
                yield f"{lbl} fold x{did}", mk(cur, cleanup(nb))


# ---------------------------------------------------------------- `(x << 24) >> 24` -> `(s8)x`
SHIFT = re.compile(r"\)\s*>>\s*(0x18|24|0x10|16)\b")


@rule
def r_shift_cast(cur):
    body = cur[1]
    for k, f in str_fields(body):
        s = nth(body, k)[2][f]
        for m in SHIFT.finditer(s):
            depth_, j = 0, m.start()
            while j >= 0:
                depth_ += (s[j] == ")") - (s[j] == "(")
                if depth_ == 0:
                    break
                j -= 1
            if j < 0:
                continue
            inner = s[j + 1 : m.start()]
            width = m.group(1)
            sm = re.match(r"^(.*?)\s*<<\s*" + re.escape(width) + r"$", inner, re.S)
            if not sm:
                continue
            typ = "s8" if width in ("0x18", "24") else "s16"
            e = sm.group(1).strip()
            if not re.match(r"^[\w.\->\[\]]+(\(.*\))?$", e, re.S):
                e = "(" + e + ")"
            nb = clone(body)
            nth(nb, k)[2][f] = s[:j] + f"({typ}){e}" + s[m.end() :]
            yield f"{typ} @{k}", mk(cur, nb)


# ---------------------------------------------------------------- locals nothing reads, and a cast the return type repeats
@rule
def r_dead_local(cur):
    body = cur[1]
    for k, (_l, _i, n, a) in enumerate(walk(body)):
        if n["k"] != "simple" or a:
            continue
        d = DECL.match(n["text"].strip())
        if (
            d
            and not re.match(r"^(return|goto|break|continue|else)\b", n["text"].strip())
            and not HELPER_STMT.match(n["text"].strip())
            and uses(body, d.group(1), n) == 0
            and "," not in n["text"]
        ):
            nb = clone(body)
            lst, i, _n, _a = nth(nb, k)
            del lst[i]
            yield f"{d.group(1)} @{k}", mk(cur, nb)


RET_CAST = re.compile(r"^return\s*\(\s*(?:u8|s8|u16|s16|u32|s32)\s*\)\s*(.+);$", re.S)


@rule
def r_ret_cast(cur):
    body = cur[1]
    for k, (_l, _i, n, _a) in enumerate(walk(body)):
        if n["k"] != "simple":
            continue
        m = RET_CAST.match(n["text"].strip())
        if m:
            nb = clone(body)
            nth(nb, k)[2]["text"] = "return " + m.group(1) + ";"
            yield f"@{k}", mk(cur, nb)


# ---------------------------------------------------------------- casts -> the member the pointer's own record type has there
WIDTH = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}
_GLOBALS = {}
_MEMBERS = {}


def global_types():
    """name -> (record type, is_pointer) from the `extern` lines of the headers."""
    if not _GLOBALS:
        pat = re.compile(
            r"^extern\s+(?:volatile\s+)?([A-Za-z_]\w*)\s*(\*?)\s*([A-Za-z_]\w*)\s*;",
            re.M,
        )
        for h in glob.glob("include/**/*.h", recursive=True) + glob.glob(
            "src/**/*.h", recursive=True
        ):
            for m in pat.finditer(Path(h).read_text(errors="replace")):
                _GLOBALS.setdefault(m.group(3), (m.group(1), bool(m.group(2))))
        _GLOBALS[""] = None
    return _GLOBALS


def local_type(head, body, name):
    """(record type, is_pointer) of a parameter or top-level local."""
    pat = re.compile(r"\b([A-Za-z_]\w*)\s*(\*?)\s*\b" + re.escape(name) + r"\s*[,;)=]")
    text = head.split("(", 1)[1] if "(" in head else head
    texts = [text.rsplit(")", 1)[0] + ")"] + [
        n["text"] for n in body if n["k"] == "simple" and n.get("text")
    ]
    for t in texts:
        m = pat.search(t)
        if m and m.group(1) not in (
            "return",
            "u8",
            "s8",
            "u16",
            "s16",
            "u32",
            "s32",
            "void",
        ):
            return m.group(1), bool(m.group(2))
    return None


def members_at(rtype, off):
    key = (rtype, off)
    if key not in _MEMBERS:
        r = subprocess.run(
            [sys.executable, "tools/symbol.py", "member", rtype, hex(off)],
            capture_output=True,
            text=True,
            check=False,
        )
        rows = []
        if r.returncode == 0:
            for ln in r.stdout.splitlines():
                parts = ln.split()
                if len(parts) == 2 and not parts[0].endswith(":"):
                    rows.append((parts[0], parts[1]))
        _MEMBERS[key] = rows
    return _MEMBERS[key]


CAST_IDX = re.compile(
    r"\(\(\s*(u8|s8|u16|s16|u32|s32)\s*\*\s*\)\s*(\w+)\s*\)\s*\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]"
)
CAST_DEREF = re.compile(
    r"\*\s*\(\s*(u8|s8|u16|s16|u32|s32)\s*\*\s*\)\s*\(\s*\(\s*(?:u8|s8|char)\s*\*\s*\)\s*(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)"
)
CAST_PLAIN = re.compile(
    r"\*\s*\(\s*(u8|s8|u16|s16|u32|s32)\s*\*\s*\)\s*(\w+)\b(?!\s*[\[(.+-])"
)


@rule
def r_cast_member(cur):
    head, body, _tail = cur
    for k, f in str_fields(body):
        s = nth(body, k)[2][f]
        if f == "text" and re.match(r"^\s*(FAKE_|#)", s):
            continue
        sites = []
        for m in CAST_IDX.finditer(s):
            sites.append(
                (m, m.group(1), m.group(2), int(m.group(3), 0) * WIDTH[m.group(1)])
            )
        for m in CAST_DEREF.finditer(s):
            sites.append((m, m.group(1), m.group(2), int(m.group(3), 0)))
        for m in CAST_PLAIN.finditer(s):
            sites.append((m, m.group(1), m.group(2), 0))
        for m, t, name, off in sites:
            ty = local_type(head, body, name) or global_types().get(name)
            if not ty:
                continue
            rtype, is_ptr = ty
            rows = members_at(rtype, off)
            if len(rows) > 1:
                alltext = " ".join(
                    n.get(g, "") or ""
                    for _l, _i, n, _a in walk(body)
                    for g in ("text", "cond")
                )
                rows = [
                    r
                    for r in rows
                    if re.search(r"(->|\.)" + re.escape(r[0]) + r"\b", alltext)
                ]
            for path, ctype in rows:
                if "unk_" in path:
                    continue
                if WIDTH.get(ctype, -1) != WIDTH[t] or "[" in path:
                    continue
                nb = clone(body)
                nth(nb, k)[2][f] = (
                    s[: m.start()]
                    + name
                    + ("->" if is_ptr else ".")
                    + path
                    + s[m.end() :]
                )
                yield f"{rtype}+{off:#x} {name}.{path}", mk(cur, nb)


FIELD_CALL = re.compile(
    r"FIELD\(\s*(u8|s8|u16|s16|u32|s32)\s*,\s*(?:\(\s*void\s*\*\s*\)\s*)?(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)[uU]?\s*\)"
)


@rule
def r_field_member(cur):
    """FIELD(T, base, off) -> base->member when the pointer's own record type has a member there."""
    head, body, _tail = cur
    for k, f in str_fields(body):
        s = nth(body, k)[2][f]
        if f == "text" and re.match(r"^\s*(FAKE_|#)", s):
            continue
        for m in FIELD_CALL.finditer(s):
            t, name, off = m.group(1), m.group(2), int(m.group(3), 0)
            ty = local_type(head, body, name) or global_types().get(name)
            if not ty:
                continue
            rtype, is_ptr = ty
            for path, ctype in members_at(rtype, off):
                if WIDTH.get(ctype, -1) != WIDTH[t] or "[" in path or "unk_" in path:
                    continue
                nb = clone(body)
                nth(nb, k)[2][f] = (
                    s[: m.start()]
                    + name
                    + ("->" if is_ptr else ".")
                    + path
                    + s[m.end() :]
                )
                yield f"{rtype}+{off:#x} {name}.{path}", mk(cur, nb)


_DECLS = {}


def declared_at(addr):
    """(type, is_array) of the header-declared `D_<addr>`, or None."""
    if not _DECLS:
        pat = re.compile(
            r"^extern\s+(?:volatile\s+|const\s+)*([A-Za-z_]\w*)\s+(D_[0-9A-F]{8})(\[[^\]]*\])?\s*;",
            re.M,
        )
        for h in glob.glob("include/**/*.h", recursive=True):
            for m in pat.finditer(Path(h).read_text(errors="replace")):
                _DECLS.setdefault(m.group(2), (m.group(1), bool(m.group(3))))
    return _DECLS.get(f"D_{addr:08X}")


MEM_LIT = re.compile(
    r"\bMEM(_PTR)?\(\s*(?:const\s+|volatile\s+)*(u8|s8|u16|s16|u32|s32)\s*,\s*0x([0-9A-Fa-f]{8})[uU]?\s*\)"
)


@rule
def r_mem_global(cur):
    """MEM(T, 0xADDR) / MEM_PTR(T, 0xADDR) -> the header-declared global at that address."""
    body = cur[1]
    for k, f in str_fields(body):
        s = nth(body, k)[2][f]
        if f == "text" and re.match(r"^\s*(FAKE_|#)", s):
            continue
        for m in MEM_LIT.finditer(s):
            d = declared_at(int(m.group(3), 16))
            if not d or WIDTH.get(d[0]) != WIDTH[m.group(2)]:
                continue
            name = f"D_{m.group(3).upper()}"
            if m.group(1):
                rep = name if d[1] else f"&{name}"
            elif d[1]:
                continue
            else:
                rep = name
            nb = clone(body)
            nth(nb, k)[2][f] = s[: m.start()] + rep + s[m.end() :]
            yield f"{name}", mk(cur, nb)


FIELD_ANY = re.compile(
    r"FIELD\(\s*(u8|s8|u16|s16|u32|s32)\s*,\s*(?:\(\s*void\s*\*\s*\)\s*)?(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)[uU]?\s*\)"
)
SCALAR_DECL = r"(?:s32|u32|u8\s*\*|u16\s*\*|s32\s*\*|void\s*\*)"


_COMMON = []


def record_candidates(path_text):
    if not _COMMON:
        cnt = collections.Counter()
        for h in glob.glob("include/**/*.h", recursive=True):
            cnt.update(
                re.findall(
                    r"\b([A-Z][a-z][A-Za-z0-9]+)\s*\*",
                    Path(h).read_text(errors="replace"),
                )
            )
        _COMMON.extend(n for n, _ in cnt.most_common(60))
    local = collections.Counter(re.findall(r"\b([A-Z][A-Za-z0-9]+)\s*\*", path_text))
    return [n for n, _ in local.most_common(4)] + [
        n for n in _COMMON if n not in local
    ][:36]


@rule
def r_field_retype(cur):
    """A scalar base used only as FIELD() base: retype it to an existing record pointer."""
    head, body, _tail = cur
    nodes = list(walk(body))
    fields = {}
    uses = collections.Counter()
    for k, (_l, _i, n, _a) in enumerate(nodes):
        for f in ("text", "cond", "init", "step"):
            v = n.get(f) if isinstance(n, dict) else None
            if not v:
                continue
            for m in FIELD_ANY.finditer(v):
                fields.setdefault(m.group(2), []).append((k, f, m))
            for w in re.findall(r"\b[A-Za-z_]\w*\b", v):
                uses[w] += 1
    for name, sites in fields.items():
        if uses[name] - len(sites) > 1:
            continue
        decl_in_head = re.search(
            r"\b" + SCALAR_DECL + r"\s*" + re.escape(name) + r"\b", head
        )
        decl_idx = None
        for k, (_l, _i, n, _a) in enumerate(nodes):
            if n["k"] == "simple" and re.match(
                r"^\s*" + SCALAR_DECL + r"\s*" + re.escape(name) + r"\s*;",
                n["text"] or "",
            ):
                decl_idx = k
        if not decl_in_head and decl_idx is None:
            continue
        offs = [(int(m.group(3), 0), WIDTH[m.group(1)]) for _k, _f, m in sites]
        for rtype in record_candidates(
            head + " ".join(str(n) for _l, _i, n, _a in nodes)
        ):
            paths = []
            for off, w in offs:
                rows = [
                    r
                    for r in members_at(rtype, off)
                    if WIDTH.get(r[1]) == w and "[" not in r[0] and "unk_" not in r[0]
                ]
                if len(rows) != 1:
                    break
                paths.append(rows[0][0])
            else:
                nb = clone(body)
                nh = head
                if decl_in_head:
                    nh = re.sub(
                        r"\b" + SCALAR_DECL + r"\s*" + re.escape(name) + r"\b",
                        f"{rtype}* {name}",
                        head,
                        count=1,
                    )
                else:
                    nth(nb, decl_idx)[2]["text"] = f"{rtype}* {name};"
                for (kk, f, m), path in sorted(
                    zip(sites, paths, strict=True), key=lambda x: -x[0][2].start()
                ):
                    node = nth(nb, kk)[2]
                    v = node[f]
                    node[f] = v[: m.start()] + f"{name}->{path}" + v[m.end() :]
                yield f"{name} as {rtype}", (nh, nb, cur[2])


def valid(cur):
    """no goto may enter a nested block (label list must enclose the goto)."""
    body = cur[1]
    lp = label_pos(body)
    for lst, _i, n, anc in walk(body):
        g = goto_of(n)
        if g:
            if g not in lp:
                return False
            ll = lp[g][0]
            if (
                ll is not lst
                and ll is not body
                and not any(
                    ll is a[0].get(a[1])
                    or ll is (a[0]["body"] if a[1] == "body" else None)
                    for a in anc
                )
            ):
                return False
    return True


# ---------------------------------------------------------------- casts: drop a pointer cast the oracle proves redundant

CAST = re.compile(r"\(\s*(?:(?:const|volatile)\s+)*[A-Za-z_]\w*\s*\*+\s*\)")
SIMPLE = re.compile(r"^\w+(?:(?:\.|->)\w+)*$")


def _operand_end(s, j):
    n = len(s)
    while j < n and s[j] == " ":
        j += 1
    st = j
    while j < n and s[j] in "&-~!":
        j += 1
    if j < n and s[j] == "(":
        j = match_close(s, j, "(", ")") + 1
    else:
        m = re.compile(r"\w+").match(s, j)
        if not m:
            return None
        j = m.end()
    while j < n:
        if s[j] == "[":
            j = match_close(s, j, "[", "]") + 1
        elif s[j] == "(":
            j = match_close(s, j, "(", ")") + 1
        elif s.startswith("->", j):
            m = re.compile(r"\w+").match(s, j + 2)
            if not m:
                break
            j = m.end()
        elif s[j] == "." and re.match(r"\.[A-Za-z_]", s[j : j + 2]):
            m = re.compile(r"\w+").match(s, j + 1)
            j = m.end()
        else:
            break
    return st, j


def drop_cast(s, m):
    r = _operand_end(s, m.end())
    if not r:
        return None
    st, j = r
    op = s[st:j]
    pre = s[: m.start()]
    if (
        op.startswith("(")
        and op.endswith(")")
        and match_close(op, 0, "(", ")") == len(op) - 1
        and SIMPLE.match(op[1:-1].strip())
    ):
        op = op[1:-1].strip()
    if (
        pre.rstrip().endswith("*")
        and op.startswith("&")
        and not pre.rstrip().endswith("**")
    ):
        pre = pre.rstrip()[:-1]
        op = op[1:]
    if (
        op.startswith("(")
        and pre.rstrip().endswith("(")
        and s[j:].lstrip().startswith(")")
        and match_close(op, 0, "(", ")") == len(op) - 1
    ):
        op = op[1:-1]
    out = pre + op + s[j:]
    out = re.sub(r"\(((?:\w+)(?:(?:\.|->)\w+)*)\)\[", r"\1[", out)
    return out


def str_fields(body):
    """(walk_index, field) for every node string that may hold a cast."""
    for k, (_lst, _i, n, _a) in enumerate(walk(body)):
        if n["k"] == "simple" and n.get("text"):
            yield k, "text"
        elif n["k"] in ("if", "while", "for", "switch", "do"):
            yield k, "cond"


@rule
def r_cast_drop(cur):
    body = cur[1]
    for k, f in str_fields(body):
        n = nth(body, k)[2]
        s = n[f]
        if f == "text" and re.match(r"^\s*(FAKE_|#)", s):
            continue
        for ci, m in enumerate(CAST.finditer(s)):
            ns = drop_cast(s, m)
            if ns is None or ns == s:
                continue
            nb = clone(body)
            nth(nb, k)[2][f] = ns
            yield f"{m.group(0)} @{k}.{ci}", mk(cur, nb)


# ---- driver
ROOT = os.getcwd()
WORK = os.path.join("build", "bodyfit")
MAX_JOBS = 6
lock = threading.Lock()
stats = {"compiles": 0, "hits": 0, "deleted": 0}
OPTS = {"tsv": os.path.join(WORK, "misses.tsv")}
DELETE = re.compile(
    r"\bgoto\b|retail keeps|structured loop|would hoist|hoist the", re.I
)


def target_map():
    cfg = {}
    for d in glob.glob("config/**/splat.yaml", recursive=True):
        t = os.path.dirname(d)[len("config/") :]
        cfg[t.replace("/", "+")] = t
    m = {}
    pat = re.compile(r"^\s*(src\+\S+?\.c)\.o\(\.text\)", re.M)
    for ld in glob.glob("build/ld/*.ld"):
        flat = os.path.basename(ld)[:-3]
        for f in pat.findall(Path(ld).read_text()):
            m[f.replace("+", "/")] = cfg.get(flat, flat.replace("+", "/"))
    return m


def split_funcs(text):
    """-> [(name, start, end, breadcrumb)] for each MATCH definition, its comment block included."""
    out = []
    for m in re.finditer(r"^MATCH [^\n]*?\b(\w+)\([^\n]*\{[ \t]*$", text, re.M):
        e = re.compile(r"^\}[ \t]*$", re.M).search(text, m.end())
        if not e:
            continue
        above = text[: m.start()].rstrip("\n").split("\n")
        k = len(above)
        while k > 0 and (
            above[k - 1].lstrip().startswith(("/*", "*", "//"))
            or above[k - 1].rstrip().endswith("*/")
        ):
            k -= 1
        start = len("\n".join(above[:k])) + (1 if k else 0)
        mm = re.search(r"/\* (func_[0-9A-Fa-f]{8}) \*/", text[start : m.start()])
        out.append((m.group(1), start, e.end(), mm.group(1) if mm else None))
    return out


def first_difference(out):
    """`+0xOFF #N/M retail <instruction> cand <instruction>` from match.sh's report."""
    m = re.search(r"\(\+(0x[0-9A-Fa-f]+), instruction (\d+) of (\d+)\)", out)
    rows = {}
    for ln in out.split("\n"):
        w = ln.split(None, 1)
        if len(w) == 2 and w[0] in ("retail", "candidate"):
            rows[w[0]] = " ".join(w[1].split()[1:])
    head = f"+{m.group(1)} #{m.group(2)}/{m.group(3)}" if m else out[:80]
    return (
        f"{head} retail {rows.get('retail', '?')} | cand {rows.get('candidate', '?')}"[
            :200
        ]
    )


class Measure:
    def __init__(self, tmap):
        self.tmap = tmap
        self.base_warn = {}
        self.lastwarn = ""
        os.makedirs(WORK, exist_ok=True)

    def run(self, path, name, bc, text):
        """Compile `text` as the unit of `path`; -> (MATCH|DIFF|WARN|ERR, first difference)."""
        target = self.tmap.get(path)
        if not target:
            return "ERR", "no target"
        d = tempfile.mkdtemp(dir=WORK)
        f = os.path.join(d, os.path.basename(path))
        logf = os.path.join(d, "cc.log")
        Path(f).write_text(text)
        env = dict(os.environ, MATCH_SRC=f, TMPDIR=d, MATCH_LOG=logf)
        r = subprocess.run(
            ["tools/match.sh", target, bc or name],
            env=env,
            capture_output=True,
            text=True,
            check=False,
        )
        out = (r.stdout + r.stderr).strip()
        warn = ""
        try:
            warn = " ".join(
                x for x in Path(logf).read_text().split("\n") if "warning" in x
            )[:200]
        except OSError:
            pass
        for x in (f, logf):
            try:
                os.unlink(x)
            except OSError:
                pass
        try:
            os.rmdir(d)
        except OSError:
            pass
        self.lastwarn = warn
        with lock:
            stats["compiles"] += 1
        if r.returncode == 0:
            if warn and not self.base_warn.get(path, True):
                return "WARN", warn
            return "MATCH", ""
        if r.returncode == 1:
            return "DIFF", first_difference(out)
        return "ERR", out.split("\n")[-1][:200]


def log_row(path, name, rname, site, status, detail):
    with lock, open(OPTS["tsv"], "a") as fh:
        fh.write(
            "\t".join([path, name, rname, site, status, detail.replace("\t", " ")])
            + "\n"
        )


def comments(body):
    """[(ord, text)] for every comment held by the tree."""
    out = []
    for _lst, _i, n, _a in walk(body):
        for c in n.get("pre") or []:
            out.append((n.get("ord", -1), c))
        if n.get("trail"):
            out.append((n.get("ord", -1), n["trail"]))
    return out


def reattach(old, new):
    """Keep every comment of `old` that `new` lost on the next surviving statement; -> deleted comments."""
    have = {}
    for _, c in comments(new):
        have[c] = have.get(c, 0) + 1
    deleted = []
    survivors = sorted(
        ((n["ord"], n) for lst, i, n, a in walk(new) if "ord" in n), key=lambda x: x[0]
    )
    for o, c in comments(old):
        if have.get(c, 0) > 0:
            have[c] -= 1
            continue
        if DELETE.search(c):
            deleted.append(c)
            continue
        sn = next(
            (x for so, x in survivors if so >= o),
            survivors[-1][1] if survivors else None,
        )
        if sn is not None:
            sn["pre"] = (sn.get("pre") or []) + [c]
    return deleted


def depth(body):
    return max((len(a) for lst, i, n, a in walk(body)), default=0)


def nparens(body):
    pat = re.compile(r"\(\(([\w.\->\[\] ]*)\)\)")
    t = 0
    for _lst, _i, n, _a in walk(body):
        for f in ("text", "cond"):
            if n.get(f):
                t += len(pat.findall(n[f]))
    return t


def dead_temps(body):
    t = 0
    for lst, i, n, _a in walk(body):
        if n["k"] == "simple" and i + 1 < len(lst) and lst[i + 1]["k"] == "simple":
            m = re.match(r"^(\w+)\s*=[^=]", n["text"].strip())
            if m and re.match(
                r"^return\s*\(?\s*" + m.group(1) + r"\s*\)?;$",
                lst[i + 1]["text"].strip(),
            ):
                t += 1
    return t


def ngoto(body):
    return sum(1 for lst, i, n, a in walk(body) if goto_of(n))


def reads_better(rname, old, new):
    """One step must not read worse: fewer gotos for a goto rule, shallow, no new double parens or dead temporaries."""
    if rname in GOTO_RULES and ngoto(new) >= ngoto(old):
        return False
    if rname in HELPER_RULES and nhelpers(new) >= nhelpers(old):
        return False
    if depth(new) > max(depth(old), 4):
        return False
    return nparens(new) <= nparens(old) and dead_temps(new) <= dead_temps(old)


def final_better(old, new, used):
    """A function's whole chain of steps must read better than the original."""
    if nparens(new) > nparens(old) or dead_temps(new) > dead_temps(old):
        return False
    if used & HELPER_RULES and nhelpers(new) >= nhelpers(old):
        return False
    if not used & GOTO_RULES:
        return True
    if ngoto(new) >= ngoto(old):
        return False
    if ngoto(new) == 0:
        return depth(new) <= max(depth(old), 3)
    return depth(new) <= max(depth(old), 2)


def process(path, meas, rules, apply, dry):
    text = Path(path).read_text()
    changed = False
    res = []
    based = []

    def compile_(name, bc, txt):
        if not based:
            based.append(1)
            fl = split_funcs(text)
            meas.base_warn[path] = True
            if fl:
                meas.run(path, fl[0][0], fl[0][3], text)
            meas.base_warn[path] = bool(meas.lastwarn)
        return meas.run(path, name, bc, txt)

    for name, s, e, bc in reversed(split_funcs(text)):
        try:
            head, body, tail = parse_function(text[s:e])
        except (ParseError, AssertionError, IndexError, ValueError):
            continue
        cur = orig = (head, body, tail)
        text0, e0, pending = text, e, []
        for _ in range(60):
            hit = None
            for rname, rule in rules:
                for site, newtree in rule(cur):
                    if not valid(newtree) or not reads_better(
                        rname, cur[1], newtree[1]
                    ):
                        continue
                    deleted = reattach(cur[1], newtree[1])
                    try:
                        ntxt = render_function(*newtree)
                    except Exception:
                        continue
                    if dry:
                        res.append((name, rname, site))
                        continue
                    st, det = compile_(name, bc, text[:s] + ntxt + text[e:])
                    if st == "MATCH":
                        hit = (rname, site, newtree, ntxt, deleted)
                        break
                    log_row(path, name, rname, site, st, det)
                if hit:
                    break
            if not hit:
                break
            rname, site, newtree, ntxt, deleted = hit
            pending.append((rname, site, deleted))
            text = text[:s] + ntxt + text[e:]
            e = s + len(ntxt)
            cur = newtree
        if not pending:
            continue
        if not final_better(orig[1], cur[1], {p[0] for p in pending}):
            for rname, site, _d in pending:
                log_row(path, name, rname, site, "REJECTED-FINAL", "")
            text, e = text0, e0
            continue
        for rname, site, deleted in pending:
            log_row(path, name, rname, site, "KEPT", "")
            for c in deleted:
                log_row(path, name, rname, site, "COMMENT-DELETED", c)
            with lock:
                stats["hits"] += 1
                stats["deleted"] += len(deleted)
            res.append((name, rname, site))
        changed = True
    if changed and apply:
        Path(path).write_text(text)
    return res


def main(argv=None):
    ap = argparse.ArgumentParser(
        description="Rewrite function bodies; keep what compiles to the same bytes."
    )
    ap.add_argument("paths", nargs="+")
    ap.add_argument(
        "-j", type=int, default=MAX_JOBS, help=f"workers, at most {MAX_JOBS}"
    )
    ap.add_argument("--apply", action="store_true", help="write the kept bodies back")
    ap.add_argument(
        "--rules", default="", help="comma list of rule names (default all)"
    )
    ap.add_argument(
        "--stats", action="store_true", help="list candidate sites without compiling"
    )
    ap.add_argument("--tsv", default=OPTS["tsv"], help="append misses and keeps here")
    a = ap.parse_args(argv)
    OPTS["tsv"] = a.tsv
    os.makedirs(os.path.dirname(os.path.abspath(a.tsv)), exist_ok=True)
    files = []
    for p in a.paths:
        files += (
            sorted(glob.glob(p + "/**/*.c", recursive=True))
            if os.path.isdir(p)
            else [p]
        )
    want = [x for x in a.rules.split(",") if x]
    rules = [(n, f) for n, f in RULES if not want or n in want]
    tmap = target_map()
    meas = Measure(tmap)
    files = [f for f in files if f in tmap]
    t0 = time.time()
    with cf.ThreadPoolExecutor(max(1, min(a.j, MAX_JOBS))) as pool:
        futs = [pool.submit(process, f, meas, rules, a.apply, a.stats) for f in files]
        for f, fu in zip(files, futs, strict=True):
            for x in fu.result():
                print(f, *x, flush=True)
    dt = max(time.time() - t0, 1e-9)
    rate = stats["compiles"] * 60 / dt
    print(
        f"files={len(files)} compiles={stats['compiles']} hits={stats['hits']} "
        f"comments_deleted={stats['deleted']} secs={dt:.1f} per_min={rate:.0f}",
        file=sys.stderr,
    )


if __name__ == "__main__":
    main()

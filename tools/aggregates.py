#!/usr/bin/env python3
"""Find the records behind plain globals, locals and parameters from the retail instructions.

    tools/aggregates.py func <target>@<func|0xADDR>     one function: its global groups, frame, params
    tools/aggregates.py scan [--image GLOB] [--tsv FILE] [--jsonl]   every built image

The scan decodes each function's words from the built images (which equal retail). It rests on
GCC 2.7.2 -O2 -G0 behaviour measured with small reproducers: a scalar global is always reached
through its own `lui` per access, while a struct member or array element read twice, or inside a
loop, gets its address built once (`lui`+`addiu`) and reused; uninitialised globals sit 4-aligned
in `.bss`; record and array locals take 8-aligned frame slots in declaration order.

- global: a materialised address (`lui`+`addiu`) used with offsets, an index register shared by
  several `%lo` addends (stride from the `sll`/`addu` chain or the loop step), a word copy run, a
  block-move loop or a `memset`/`memcpy`/`bzero` call with a constant size marks one object;
- local: address-taken stack slots, sub-word stack accesses and copies into the frame mark a record
  or array local; the C locals of the function are listed beside it;
- param: home-slot stores of a0-a3 with member reads, halfwords packed into an argument register
  before a call, and fixed offsets read through an incoming pointer.

Each candidate is matched against the record layouts of `include/` (SDK and kit first).
Rows: kind, image, owner, range, members (`+off:width`, `s`/`u` from the load), evidence, the
current declarations, fitting types, confidence, the readers and their `FAKE_` helper count.
"""

from __future__ import annotations

import argparse
import fnmatch
import json
import re
import subprocess
import sys
import tempfile
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path

# --- decoding -------------------------------------------------------------------------------

LOADS = {
    0x20: (1, True),
    0x21: (2, True),
    0x23: (4, None),
    0x24: (1, False),
    0x25: (2, False),
}
STORES = {0x28: 1, 0x29: 2, 0x2B: 4}
UNALIGNED = {0x22: "lwl", 0x26: "lwr", 0x2A: "swl", 0x2E: "swr"}
GTE_MEM = {0x32: False, 0x3A: True}  # lwc2, swc2
BRANCHES = {0x04, 0x05, 0x06, 0x07}
SP, RA, ZERO = 29, 31, 0
ARGS = (4, 5, 6, 7)
CALLER_SAVED = (*range(1, 16), 24, 25, 31)
MEMORY_CALLS = {  # name: (address args, size arg)
    "memset": ((4,), 6),
    "bzero": ((4,), 5),
    "memcpy": ((4, 5), 6),
    "memmove": ((4, 5), 6),
    "bcopy": ((4, 5), 6),
}


@dataclass(frozen=True, slots=True)
class Insn:
    pc: int
    op: int
    rs: int
    rt: int
    rd: int
    sa: int
    funct: int
    imm: int  # sign-extended
    uimm: int

    @property
    def target(self) -> int:
        return self.pc + 4 + (self.imm << 2)


def decode(word: int, pc: int) -> Insn:
    """Split one MIPS I word into its fields."""
    uimm = word & 0xFFFF
    return Insn(
        pc,
        word >> 26,
        (word >> 21) & 31,
        (word >> 16) & 31,
        (word >> 11) & 31,
        (word >> 6) & 31,
        word & 63,
        uimm - 0x10000 if uimm & 0x8000 else uimm,
        uimm,
    )


def jal_target(word: int, pc: int) -> int:
    return ((pc + 4) & 0xF0000000) | ((word & 0x3FFFFFF) << 2)


def writes(i: Insn) -> int | None:
    """Return the register an instruction writes, or None."""
    if i.op == 0:
        if i.funct in (0x08, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):
            return None
        return i.rd or None
    if i.op == 0x03:
        return RA
    if i.op == 0x01:
        return RA if i.rt in (0x10, 0x11) else None
    if i.op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F) or i.op in LOADS:
        return i.rt or None
    if i.op in (0x22, 0x26):
        return i.rt or None
    if i.op == 0x12 and i.rs in (0, 2):  # mfc2, cfc2
        return i.rt or None
    if i.op == 0x10 and i.rs == 0:  # mfc0
        return i.rt or None
    return None


def is_ram(addr: int) -> bool:
    return 0x80000000 <= addr < 0x80200000 or 0x1F800000 <= addr < 0x1F800400


# --- values ---------------------------------------------------------------------------------


@dataclass(frozen=True, slots=True)
class Val:
    """c + k*tok; tok None is the constant c."""

    c: int
    tok: str | None = None
    k: int = 1

    def add(self, other: Val) -> Val | None:
        if other.tok is None:
            return Val((self.c + other.c) & 0xFFFFFFFF, self.tok, self.k)
        if self.tok is None:
            return Val((self.c + other.c) & 0xFFFFFFFF, other.tok, other.k)
        if self.tok == other.tok:
            return Val((self.c + other.c) & 0xFFFFFFFF, self.tok, self.k + other.k)
        return None

    def scale(self, m: int) -> Val:
        return Val((self.c * m) & 0xFFFFFFFF, self.tok, self.k * m)


@dataclass(frozen=True, slots=True)
class Loc:
    """A memory place: space `abs` (address), `stack` (sp offset), `arg` (a0-a3 base) or `ptr`."""

    space: str
    key: str
    off: int


@dataclass(frozen=True, slots=True)
class Access:
    pc: int
    loc: Loc
    width: int
    signed: bool | None
    store: bool
    via: str  # macro, base, index, stack, arg, ptr, gte, unaligned
    group: int = -1  # pc of the lui / la that made the base
    index: str = ""
    stride: int = 0


@dataclass(frozen=True, slots=True)
class Copy:
    src: Loc
    dst: Loc
    width: int


@dataclass(frozen=True, slots=True)
class Call:
    pc: int
    target: int
    args: tuple[Val | None, ...]
    packed: tuple[tuple[int, tuple[tuple[Loc, int, int], ...]], ...] = ()


@dataclass
class Facts:
    """What one function's instructions show."""

    name: str
    addr: int
    frame: int = 0
    saved: set[int] = field(default_factory=set)
    accesses: list[Access] = field(default_factory=list)
    copies: list[Copy] = field(default_factory=list)
    blocks: list[tuple[Loc, Loc, int]] = field(default_factory=list)
    calls: list[Call] = field(default_factory=list)
    taken: dict[int, list[int]] = field(
        default_factory=dict
    )  # stack offset -> pcs of addiu r,sp,N
    homes: dict[int, int] = field(
        default_factory=dict
    )  # arg register -> home offset stored
    shared_lui: int = 0


def _loc_of(v: Val, imm: int, frame: int) -> tuple[Loc, int, str] | None:
    """Place a base value plus displacement; returns (loc, stride, index token)."""
    if v.tok is None:
        addr = (v.c + imm) & 0xFFFFFFFF
        return (Loc("abs", "", addr), 0, "") if is_ram(addr) else None
    if v.tok == "sp" and v.k == 1:
        return Loc("stack", "", v.c + imm), 0, ""
    if v.tok.startswith("arg") and v.k == 1:
        return Loc("arg", v.tok, v.c + imm), 0, ""
    addr = (v.c + imm) & 0xFFFFFFFF
    if is_ram(addr) and v.c:
        return Loc("abs", "", addr), v.k, v.tok
    if v.k == 1:
        return Loc("ptr", v.tok, v.c + imm), 0, ""
    return None


def scan(name: str, addr: int, words: tuple[int, ...] | list[int]) -> Facts:
    """Run the value tracker over one function and collect its memory facts."""
    insns = [decode(w, addr + 4 * n) for n, w in enumerate(words)]
    facts = Facts(name, addr)
    end = addr + 4 * len(insns)
    labels: set[int] = set()
    defs: dict[int, int] = defaultdict(int)
    steps: dict[int, set[int]] = defaultdict(set)
    for i in insns:
        if i.op in BRANCHES or (i.op == 0x01 and i.rt in (0, 1)):
            if addr <= i.target < end:
                labels.add(i.target)
        if i.op == 0x02:
            t = jal_target(words[(i.pc - addr) // 4], i.pc)
            if addr <= t < end:
                labels.add(t)
        r = writes(i)
        if r is not None:
            defs[r] += 1
            if i.op == 0x09 and i.rs == r:
                steps[r].add(i.imm)
        if i.op == 0x09 and i.rs == SP and i.rt == SP and i.imm < 0 and not facts.frame:
            facts.frame = -i.imm

    val: list[Val | None] = [None] * 32
    origin: list[tuple[str, int] | None] = [None] * 32
    prov: list[tuple[Loc, int] | None] = [None] * 32
    parts: list[tuple[tuple[Loc, int, int], ...] | None] = [None] * 32
    lui_uses: dict[int, set[int]] = defaultdict(set)
    val[ZERO] = Val(0)
    val[SP] = Val(0, "sp")
    for n, r in enumerate(ARGS):
        val[r] = Val(0, f"arg{n}")
    hi_lo: Val | None = None
    pending_call: Insn | None = None
    reset_after = -1
    pre: dict[int, list[Val | None]] = {}
    written: set[int] = set()

    def stable(r: int) -> bool:
        return r in (ZERO, SP) or defs[r] <= 1

    def opaque(r: int, pc: int) -> None:
        val[r] = Val(0, f"{pc:x}.{r}")
        origin[r] = None
        prov[r] = None
        parts[r] = None

    for idx, i in enumerate(insns):
        if i.pc in labels or idx == reset_after:
            pre[i.pc] = list(val)
            for r in range(1, 32):
                if r != SP and not stable(r):
                    opaque(r, i.pc)
        w = words[idx]
        r_out = writes(i)
        new: Val | None = None
        new_origin = None
        new_prov = None
        new_parts = None

        if i.op == 0x0F:  # lui
            new = Val((i.uimm << 16) & 0xFFFFFFFF)
            new_origin = ("lui", i.pc)
        elif i.op == 0x09:  # addiu
            base = val[i.rs]
            if i.rs == SP and i.rt != SP:
                new = Val(i.imm, "sp")
                facts.taken.setdefault(i.imm, []).append(i.pc)
            elif base is not None:
                new = base.add(Val(i.imm))
                o = origin[i.rs]
                if (
                    o is not None
                    and new is not None
                    and new.tok is None
                    and is_ram(new.c)
                ):
                    new_origin = ("la", i.pc if o[0] == "lui" else o[1])
        elif i.op == 0x0D:  # ori
            base = val[i.rs]
            if base is not None and base.tok is None:
                new = Val(base.c | i.uimm)
        elif i.op == 0 and i.funct in (0x21, 0x25, 0x20):  # addu, or, add
            a, b = val[i.rs], val[i.rt]
            if i.funct == 0x25 and (a is None or b is None or a.tok or b.tok):
                pa, pb = parts[i.rs], parts[i.rt]
                if pa and pb and i.rs != i.rt:
                    new_parts = pa + pb
            if a is not None and b is not None:
                if i.rt == ZERO or i.rs == ZERO:
                    keep = i.rs if i.rt == ZERO else i.rt
                    new = val[keep]
                    new_origin = origin[keep]
                    new_prov = prov[keep]
                    new_parts = parts[keep]
                elif i.funct != 0x25:
                    new = a.add(b)
                    o = origin[i.rs] or origin[i.rt]
                    if new is not None and o is not None and o[0] == "la":
                        new_origin = o
        elif i.op == 0 and i.funct == 0x23:  # subu
            a, b = val[i.rs], val[i.rt]
            if a is not None and b is not None:
                new = a.add(b.scale(-1))
        elif i.op == 0 and i.funct == 0x00 and w:  # sll
            a = val[i.rt]
            if a is not None:
                new = a.scale(1 << i.sa)
            if parts[i.rt] or prov[i.rt]:
                src = parts[i.rt] or ((prov[i.rt][0], prov[i.rt][1], 0),)  # type: ignore[index]
                new_parts = tuple((loc, wd, sh + i.sa) for loc, wd, sh in src)
        elif i.op == 0 and i.funct in (0x18, 0x19):  # mult
            a, b = val[i.rs], val[i.rt]
            hi_lo = None
            if a is not None and b is not None:
                if b.tok is None:
                    hi_lo = a.scale(b.c)
                elif a.tok is None:
                    hi_lo = b.scale(a.c)
        elif i.op == 0 and i.funct == 0x12:  # mflo
            new = hi_lo
        elif i.op == 0x0C:  # andi
            if prov[i.rs] is not None and i.uimm in (0xFF, 0xFFFF):
                new_prov = prov[i.rs]

        # memory
        if i.op in LOADS or i.op in STORES or i.op in UNALIGNED or i.op in GTE_MEM:
            base = val[i.rs]
            o = origin[i.rs]
            placed = _loc_of(base, i.imm, facts.frame) if base is not None else None
            if i.rs == SP:
                placed = (Loc("stack", "", i.imm), 0, "")
            if placed is not None:
                loc, stride, index = placed
                if i.op in LOADS:
                    width, signed = LOADS[i.op]
                    store = False
                elif i.op in STORES:
                    width, signed, store = STORES[i.op], None, True
                elif i.op in GTE_MEM:
                    width, signed, store = 4, None, GTE_MEM[i.op]
                else:
                    kind = UNALIGNED[i.op]
                    width, signed, store = 4, None, kind.startswith("s")
                    if kind in ("lwl", "swl"):
                        loc = Loc(loc.space, loc.key, loc.off - 3)
                if loc.space == "abs":
                    if index:
                        via = "index"
                        if stride == 1 and index.split(".")[-1].isdigit():
                            reg = int(index.split(".")[-1])
                            ups = {s for s in steps.get(reg, ()) if s > 0}
                            if len(ups) == 1:
                                stride = ups.pop()
                    elif o is not None and o[0] == "la":
                        via = "base"
                    else:
                        via = "macro"
                        if o is not None:
                            lui_uses[o[1]].add(loc.off)
                else:
                    via = loc.space
                if i.op in GTE_MEM:
                    via = "gte" if loc.space != "abs" else via
                if i.op in UNALIGNED:
                    via = "unaligned"
                group = o[1] if o is not None else -1
                facts.accesses.append(
                    Access(i.pc, loc, width, signed, store, via, group, index, stride)
                )
                if i.op in LOADS or i.op == 0x26 or i.op == 0x22:
                    new_prov = (loc, width)
                    new = Val(0, f"{i.pc:x}.{i.rt}")
                elif store and prov[i.rt] is not None:
                    src, swidth = prov[i.rt]  # type: ignore[misc]
                    if swidth == width and src != loc:
                        facts.copies.append(Copy(src, loc, width))
                if (
                    store
                    and i.rs == SP
                    and i.rt in ARGS
                    and facts.frame
                    and i.imm >= facts.frame
                ):
                    facts.homes[i.rt - 4] = i.imm - facts.frame
                if (
                    store
                    and i.rs == SP
                    and i.rt in (*range(16, 24), 30, RA)
                    and i.rt not in written
                ):
                    facts.saved.add(i.imm)
            elif i.op in LOADS:
                new_prov = None

        # block move: bne rA, rB where rB = rA_preloop + K and rA steps by 16
        if i.op == 0x05 and addr <= i.target < end and i.target in pre:
            ra_, rb_ = i.rs, i.rt
            for a_, b_ in ((ra_, rb_), (rb_, ra_)):
                if 16 in steps.get(a_, ()) and val[b_] is not None:
                    start = pre[i.target][a_]
                    bound = val[b_]
                    if (
                        start is not None
                        and bound is not None
                        and start.tok == bound.tok
                    ):
                        size = (bound.c - start.c) & 0xFFFFFFFF
                        others = [
                            r
                            for r in steps
                            if r != a_ and 16 in steps[r] and pre[i.target][r]
                        ]
                        for r in others:
                            dst = pre[i.target][r]
                            if 16 <= size <= 0x4000 and dst is not None:
                                s = _loc_of(start, 0, facts.frame)
                                d = _loc_of(dst, 0, facts.frame)
                                if s and d:
                                    facts.blocks.append((s[0], d[0], size))

        if r_out is not None:
            if r_out == SP:
                pass
            else:
                if new is None and r_out != ZERO:
                    new = Val(0, f"{i.pc:x}.{r_out}")
                val[r_out] = new
                origin[r_out] = new_origin
                prov[r_out] = new_prov
                parts[r_out] = new_parts
                written.add(r_out)

        if pending_call is not None:
            call = pending_call
            pending_call = None
            packed = tuple(
                (n, parts[r])
                for n, r in enumerate(ARGS)
                if parts[r] and len(parts[r]) >= 2  # type: ignore[arg-type]
            )
            facts.calls.append(
                Call(
                    call.pc,
                    jal_target(words[(call.pc - addr) // 4], call.pc),
                    tuple(val[r] for r in ARGS),
                    packed,
                )  # type: ignore[arg-type]
            )
            for r in CALLER_SAVED:
                opaque(r, i.pc)
        if i.op == 0x03:
            pending_call = i
        if (
            i.op == 0x02
            or (i.op == 0 and i.funct == 0x08)
            or (i.op == 0x04 and i.rs == 0 and i.rt == 0)
        ):
            reset_after = idx + 2

    facts.shared_lui = sum(1 for offs in lui_uses.values() if len(offs) >= 2)
    return facts


# --- record layouts -------------------------------------------------------------------------

SCALARS = {
    "char": (1, False),
    "signed char": (1, True),
    "unsigned char": (1, False),
    "s8": (1, True),
    "u8": (1, False),
    "bool8": (1, False),
    "short": (2, True),
    "unsigned short": (2, False),
    "s16": (2, True),
    "u16": (2, False),
    "int": (4, True),
    "unsigned int": (4, False),
    "long": (4, True),
    "unsigned long": (4, False),
    "s32": (4, True),
    "u32": (4, False),
    "bool": (4, True),
    "unsigned": (4, False),
    "long long": (8, True),
    "s64": (8, True),
    "u64": (8, False),
    "float": (4, None),
}
LAYOUT_LINE = re.compile(r"^\s*(\d+)(?::\d+-\d+)? \|( +)(.+?) (\w+)$")
PROBE = re.compile(r"^\s*0 \| struct __probe_(\w+)$")
SIZE = re.compile(r"\[sizeof=(\d+), align=(\d+)")


@dataclass(frozen=True, slots=True)
class Leaf:
    off: int
    width: int
    signed: bool | None
    path: str


@dataclass(frozen=True, slots=True)
class Layout:
    name: str
    size: int
    align: int
    leaves: tuple[Leaf, ...]


def _scalar(ctype: str) -> tuple[int, bool | None] | None:
    t = " ".join(ctype.replace("const ", "").replace("volatile ", "").split())
    if t.endswith("*") or "(*)" in t:
        return 4, None
    if t.startswith("enum "):
        return 4, None
    return SCALARS.get(t)


def _array(ctype: str) -> tuple[str, list[int]] | None:
    m = re.match(r"^(.*?)((?:\[\d+\])+)$", ctype.strip())
    if not m:
        return None
    return m.group(1).strip(), [int(n) for n in re.findall(r"\[(\d+)\]", m.group(2))]


def parse_layouts(text: str) -> dict[str, Layout]:
    """Read `struct __probe_<Name> { <Name> x; }` blocks of clang's record-layout dump."""
    out: dict[str, Layout] = {}
    for block in text.split("*** Dumping AST Record Layout"):
        lines = block.strip("\n").splitlines()
        if not lines:
            continue
        head = PROBE.match(lines[0])
        if not head:
            continue
        name = head.group(1)
        rows = []
        for line in lines[1:]:
            m = LAYOUT_LINE.match(line)
            if m:
                rows.append((int(m.group(1)), len(m.group(2)), m.group(3), m.group(4)))
        size_m = SIZE.search(block)
        if not rows or not size_m:
            continue
        top = rows[0]
        size = int(size_m.group(1))
        # the probe wraps one member `x`: its size is the probe size
        leaves: list[Leaf] = []
        path: list[tuple[int, str]] = []
        for n, (off, depth, ctype, member) in enumerate(rows[1:], 1):
            while path and path[-1][0] >= depth:
                path.pop()
            path.append((depth, member))
            deeper = n + 1 < len(rows) and rows[n + 1][1] > depth
            if deeper:
                continue
            dotted = ".".join(p for _, p in path)
            sc = _scalar(ctype)
            arr = _array(ctype)
            if sc:
                leaves.append(Leaf(off - top[0], sc[0], sc[1], dotted))
            elif arr:
                elem = _scalar(arr[0])
                count = 1
                for d in arr[1]:
                    count *= d
                if elem and count <= 256:
                    for e in range(count):
                        leaves.append(
                            Leaf(
                                off - top[0] + e * elem[0],
                                elem[0],
                                elem[1],
                                f"{dotted}[{e}]",
                            )
                        )
        if top[3] == "x":
            out[name] = Layout(name, size, int(size_m.group(2)), tuple(leaves))
    return out


def _typedef_names(text: str) -> set[str]:
    names = set(
        re.findall(
            r"^\s*}\s*(?:__attribute__\(\(\w+\)\)\s*)?([A-Za-z_]\w*)\s*;", text, re.M
        )
    )
    names |= set(
        re.findall(r"typedef\s+(?:struct|union)\s+\w+\s+([A-Za-z_]\w*)\s*;", text)
    )
    return names


def fit(
    layouts: dict[str, Layout],
    members: dict[int, set[tuple[int, bool | None]]],
    span: int,
    stride: int = 0,
    limit: int = 3,
) -> list[str]:
    """Return the record types whose leaves sit at every accessed offset with that width."""
    if not members:
        return []
    scored = []
    for lay in layouts.values():
        if stride:
            if lay.size != stride:
                continue
        elif lay.size < span or lay.size > max(span * 4, span + 16):
            continue
        if not lay.leaves:
            continue
        starts: dict[int, list[Leaf]] = defaultdict(list)
        for leaf in lay.leaves:
            starts[leaf.off].append(leaf)
        ok = 0
        for off, uses in members.items():
            here = starts.get(off % stride if stride else off, [])
            if any(
                all(
                    leaf.width == w
                    and (s is None or leaf.signed is None or leaf.signed == s)
                    for w, s in uses
                    if w != 4 or leaf.width == 4
                )
                and any(leaf.width == w for w, _ in uses)
                for leaf in here
            ):
                ok += 1
        if ok == len(members):
            sdk = lay.name.isupper()
            scored.append((not sdk, abs(lay.size - max(span, stride)), lay.name))
    scored.sort()
    return [name for _, _, name in scored[:limit]]


# --- C side ---------------------------------------------------------------------------------

DECL = re.compile(
    r"^(?:extern\s+|static\s+)?(?:const\s+)?(?:volatile\s+)?"
    r"((?:struct\s+|union\s+|unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*)*)\s*\**\s*"
    r"([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?:=|;|__attribute__)",
    re.M,
)
LOCAL = re.compile(
    r"^\s+(?:static\s+|register\s+|const\s+|volatile\s+)*"
    r"((?:struct\s+|union\s+|unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s+([^;(){}=]+?(?:=[^;]*)?);",
    re.M,
)
KEYWORDS = {
    "return",
    "goto",
    "else",
    "case",
    "do",
    "if",
    "while",
    "for",
    "switch",
    "break",
    "continue",
}


def c_declarations(texts: list[str]) -> dict[str, str]:
    """Map each file-scope object name to its declared type, from header and source text."""
    out: dict[str, str] = {}
    for text in texts:
        for m in DECL.finditer(text):
            ctype, name, dims = m.group(1), m.group(2), m.group(3)
            if ctype in ("typedef", "return", "struct", "union", "enum", "define"):
                continue
            out.setdefault(name, " ".join((ctype + dims).split()))
    return out


def function_body(text: str, name: str) -> str | None:
    """Return the `{...}` body of a C function definition, or None."""
    for m in re.finditer(rf"\b{re.escape(name)}\s*\(", text):
        line_start = text.rfind("\n", 0, m.start()) + 1
        head = text[line_start : m.start()]
        if not head or head[0].isspace() or "=" in head or "#define" in head:
            continue
        close = text.find(")", m.end())
        brace = text.find("{", m.end())
        semi = text.find(";", m.end())
        if brace < 0 or (0 <= semi < brace):
            continue
        depth = 0
        for n in range(brace, len(text)):
            if text[n] == "{":
                depth += 1
            elif text[n] == "}":
                depth -= 1
                if depth == 0:
                    return text[close + 1 : n + 1] if close > 0 else text[brace : n + 1]
    return None


def c_locals(body: str) -> list[tuple[str, str, bool]]:
    """Return (type, name+dims, address-taken) for each local the body declares."""
    out = []
    for m in LOCAL.finditer(body):
        ctype = m.group(1)
        if ctype in KEYWORDS or ctype.isupper() and ctype.startswith("FAKE"):
            continue
        for part in m.group(2).split(","):
            decl = part.split("=")[0].strip().lstrip("*").strip()
            nm = re.match(r"([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)$", decl)
            if not nm:
                continue
            taken = re.search(rf"&\s*{re.escape(nm.group(1))}\b", body) is not None
            out.append((ctype, nm.group(1) + nm.group(2), taken))
    return out


# --- objects --------------------------------------------------------------------------------


@dataclass
class Group:
    """One candidate object: global address range, frame range, or parameter record."""

    kind: str
    image: str
    owner: str
    start: int
    end: int
    members: dict[int, set[tuple[int, bool | None]]] = field(default_factory=dict)
    evidence: dict[str, int] = field(default_factory=lambda: defaultdict(int))
    readers: set[str] = field(default_factory=set)
    stride: int = 0
    decls: str = ""
    fits: list[str] = field(default_factory=list)
    confidence: str = "low"
    helpers: int = 0
    note: str = ""

    def add(self, off: int, width: int, signed: bool | None) -> None:
        self.members.setdefault(off, set()).add((width, signed))

    @property
    def score(self) -> int:
        return sum(self.evidence.values())


def members_text(
    members: dict[int, set[tuple[int, bool | None]]], base: int = 0
) -> str:
    out = []
    for off in sorted(members):
        widths = sorted({w for w, _ in members[off]})
        signs = {s for _, s in members[off] if s is not None}
        sign = (
            "s"
            if signs == {True}
            else "u"
            if signs == {False}
            else "su"
            if signs
            else ""
        )
        out.append(f"+{off - base:#x}:{'/'.join(map(str, widths))}{sign}")
    return " ".join(out)


def global_evidence(
    image: str, facts: list[Facts]
) -> list[tuple[str, str, list[tuple[int, int, bool | None]], int]]:
    """Return (kind, reader, [(addr, width, signed)], stride) for each grouping fact of one image."""
    out = []
    for f in facts:
        bases: dict[int, list[Access]] = defaultdict(list)
        luis: dict[int, list[Access]] = defaultdict(list)
        index: dict[str, list[Access]] = defaultdict(list)
        for a in f.accesses:
            if a.loc.space != "abs":
                continue
            if a.via in ("base", "unaligned") and a.group >= 0:
                bases[a.group].append(a)
            elif a.via == "macro" and a.group >= 0:
                luis[a.group].append(a)
            elif a.via == "index":
                index[a.index].append(a)
        for accs in bases.values():
            out.append(
                ("base", f.name, [(a.loc.off, a.width, a.signed) for a in accs], 0)
            )
        for accs in luis.values():
            if len({a.loc.off for a in accs}) >= 2:
                out.append(
                    ("lui", f.name, [(a.loc.off, a.width, a.signed) for a in accs], 0)
                )
        for accs in index.values():
            stride = max((a.stride for a in accs), default=0)
            addrs = {a.loc.off for a in accs}
            spread = max(addrs) - min(addrs)
            if (
                stride > 1
                and spread < stride
                and (len(addrs) >= 2 or stride > accs[0].width)
            ):
                out.append(
                    (
                        "stride",
                        f.name,
                        [(a.loc.off, a.width, a.signed) for a in accs],
                        stride,
                    )
                )
            elif len(addrs) >= 2 and stride and spread >= stride:
                out.append(
                    (
                        "parallel",
                        f.name,
                        [(a.loc.off, a.width, a.signed) for a in accs],
                        stride,
                    )
                )
        runs: dict[tuple, list[Copy]] = defaultdict(list)
        for c in f.copies:
            key = (
                c.src.space,
                c.src.key,
                c.dst.space,
                c.dst.key,
                c.dst.off - c.src.off,
            )
            runs[key].append(c)
        for (ss, _, ds, _, _), cs in runs.items():
            if len(cs) < 2:
                continue
            for side, space in (("src", ss), ("dst", ds)):
                if space == "abs":
                    out.append(
                        (
                            "copy",
                            f.name,
                            [(getattr(c, side).off, c.width, None) for c in cs],
                            0,
                        )
                    )
        for src, dst, size in f.blocks:
            for loc in (src, dst):
                if loc.space == "abs":
                    out.append(
                        (
                            "block",
                            f.name,
                            [(loc.off, 4, None), (loc.off + size - 4, 4, None)],
                            0,
                        )
                    )
    return out


def memory_call_evidence(
    facts: list[Facts], names: dict[int, str]
) -> list[tuple[str, str, list[tuple[int, int, bool | None]], int]]:
    out = []
    for f in facts:
        for call in f.calls:
            spec = MEMORY_CALLS.get(names.get(call.target, ""))
            if not spec:
                continue
            addr_regs, size_reg = spec
            size = call.args[size_reg - 4]
            if size is None or size.tok is not None or not 0 < size.c <= 0x10000:
                continue
            for r in addr_regs:
                v = call.args[r - 4]
                if v is not None and v.tok is None and is_ram(v.c):
                    out.append(
                        (
                            "memcall",
                            f.name,
                            [(v.c, 1, None), (v.c + size.c - 1, 1, None)],
                            0,
                        )
                    )
    return out


#: A fact wider than this (a memset over a whole region) stays its own row and joins nothing.
WIDE = 0x800


def merge_globals(image: str, evidence, accesses_by_addr) -> list[Group]:
    """Union the address ranges each fact asserts into objects."""
    spans = []
    for kind, reader, items, stride in evidence:
        lo = min(a for a, _, _ in items)
        hi = max(a + w for a, w, _ in items)
        spans.append((lo, hi, kind, reader, items, stride))
    spans.sort(key=lambda s: (s[0], s[1]))
    groups: list[Group] = []
    for lo, hi, kind, reader, items, stride in spans:
        last = groups[-1] if groups else None
        joins = (
            last is not None
            and hi - lo <= WIDE
            and last.end - last.start <= WIDE
            and (
                lo < last.end
                or (
                    stride
                    and stride == last.stride
                    and lo - last.end < 16 * stride
                    and reader in last.readers
                )
            )
            and not (stride and last.stride and stride != last.stride)
        )
        if joins and last is not None:
            g = last
            g.end = max(g.end, hi)
        else:
            g = Group("global", image, "", lo, hi)
            groups.append(g)
        g.evidence[kind] += 1
        g.readers.add(reader)
        if stride and kind == "stride":
            g.stride = g.stride or stride
        for a, w, s in items:
            g.add(a, w, s)
    for g in groups:
        if g.end - g.start > WIDE:
            g.note = "a call or copy spans the region: check it is one object"
            continue
        for a, uses in accesses_by_addr.items():
            if g.start <= a < g.end:
                for w, s in uses:
                    g.add(a, w, s)
    return groups


# --- reporting --------------------------------------------------------------------------------


def confidence(g: Group) -> str:
    """high: two members joined by a base, copy or stride; medium: one aggregate access form."""
    ev = g.evidence
    joined = sum(
        ev.get(k, 0) for k in ("base", "copy", "block", "memcall", "lui", "stride")
    )
    if g.end - g.start > WIDE:
        return "low"
    if (
        joined
        and len(g.members) >= 2
        and (
            ev.get("base")
            or ev.get("copy")
            or ev.get("block")
            or ev.get("stride", 0) >= 2
        )
    ):
        return "high"
    if joined:
        return "medium"
    return "low"


def evidence_text(g: Group) -> str:
    return ",".join(f"{k}={v}" for k, v in sorted(g.evidence.items()))


def row(g: Group) -> list[str]:
    span = (
        f"{g.start:#010x}-{g.end:#010x}"
        if g.kind == "global"
        else f"{g.start:#x}-{g.end:#x}"
    )
    return [
        g.kind,
        g.image,
        g.owner,
        span,
        (f"[stride {g.stride:#x}] " if g.stride else "")
        + members_text(g.members, g.start if g.kind == "global" else 0),
        str(g.score) + (f" ({evidence_text(g)})" if g.evidence else ""),
        g.decls,
        ",".join(g.fits) or "-",
        g.confidence,
        str(g.helpers),
        ",".join(sorted(g.readers)[:6])
        + (f",+{len(g.readers) - 6}" if len(g.readers) > 6 else ""),
        g.note,
    ]


HEADER = [
    "kind",
    "image",
    "owner",
    "range",
    "members",
    "evidence",
    "declarations",
    "fits",
    "confidence",
    "helpers",
    "readers",
    "note",
]


# --- frames and params ------------------------------------------------------------------------


def frame_groups(
    image: str,
    f: Facts,
    layouts: dict[str, Layout],
    protos: dict[str, list[str]],
    names: dict[int, str],
) -> list[Group]:
    """Group stack slots into the record and array locals the frame shows."""
    if not f.frame:
        return []
    stack = [
        a
        for a in f.accesses
        if a.loc.space == "stack" and a.loc.off < f.frame and a.loc.off not in f.saved
    ]
    starts = set()
    for off in f.taken:
        if 0 <= off < f.frame:
            starts.add(off)
    sub = sorted({a.loc.off for a in stack if a.width < 4})
    saved = f.saved
    groups: list[Group] = []
    passed: dict[int, list[str]] = defaultdict(list)
    for c in f.calls:
        callee = names.get(c.target, f"func_{c.target:08X}")
        params = protos.get(callee, [])
        for n, v in enumerate(c.args):
            if v is not None and v.tok == "sp" and v.k == 1 and v.c in f.taken:
                ptype = params[n] if n < len(params) else "?"
                passed[v.c].append(f"{callee}#{n}:{ptype}")
    anchors = sorted(starts | {o for o in sub if o % 8 == 0 and o not in starts})
    if not anchors:
        return []
    bounds = anchors + [f.frame]
    for n, lo in enumerate(anchors):
        hi = min([bounds[n + 1], *(s for s in saved if lo < s)])
        accs = [a for a in stack if lo <= a.loc.off < hi]
        g = Group("local", image, f.name, lo, hi)
        for a in accs:
            g.add(a.loc.off - lo, a.width, a.signed)
        if lo in f.taken:
            g.evidence["taken"] += len(f.taken[lo])
        if passed.get(lo):
            g.evidence["passed"] += len(passed[lo])
            g.note = "; ".join(sorted(set(passed[lo]))[:3])
        subw = {a.loc.off for a in accs if a.width < 4}
        if subw:
            g.evidence["subword"] += len(subw)
        cps = [
            c
            for c in f.copies
            if c.dst.space == "stack"
            and lo <= c.dst.off < hi
            or c.src.space == "stack"
            and lo <= c.src.off < hi
        ]
        if len(cps) >= 2:
            g.evidence["copy"] += len(cps)
        # word-only slots nobody takes the address of are spills (B5)
        multi = len(g.members) >= 2 and bool(subw or lo in f.taken or len(cps) >= 2)
        if not (multi or passed.get(lo)):
            continue
        g.end = max(
            lo
            + max((o + max(w for w, _ in u) for o, u in g.members.items()), default=0),
            lo,
        )
        span = g.end - g.start
        typed = [
            t
            for t in (p.split(":", 1)[1] for p in passed.get(lo, []))
            if t and t != "?"
        ]
        g.fits = sorted(
            {t.replace("*", "").replace("const", "").strip() for t in typed if "*" in t}
            - {"void", "u8", "s8", "char"}
        )[:2]
        g.fits += [t for t in fit(layouts, g.members, span) if t not in g.fits][
            : 3 - len(g.fits)
        ]
        g.confidence = (
            "high"
            if (multi and (g.evidence.get("taken") or g.evidence.get("copy"))) or typed
            else "medium"
            if multi
            else "low"
        )
        groups.append(g)
    return groups


def param_groups(image: str, f: Facts, layouts: dict[str, Layout]) -> list[Group]:
    out = []
    by_arg: dict[str, Group] = {}
    for a in f.accesses:
        if a.loc.space == "arg":
            g = by_arg.setdefault(
                a.loc.key, Group("param", image, f"{f.name}({a.loc.key})", 0, 0)
            )
            g.add(a.loc.off, a.width, a.signed)
            g.evidence["offset"] += 1
    for g in by_arg.values():
        if len(g.members) < 2:
            continue
        g.end = max(o + max(w for w, _ in u) for o, u in g.members.items())
        g.start = 0
        g.fits = fit(layouts, g.members, g.end)
        g.confidence = "medium" if len(g.members) >= 3 else "low"
        out.append(g)
    for n, home in f.homes.items():
        lo = home
        accs = [
            a
            for a in f.accesses
            if a.loc.space == "stack"
            and lo + f.frame <= a.loc.off + 0 < lo + f.frame + 16
        ]
        g = Group("param", image, f"{f.name}(home a{n})", 0, 4)
        for a in accs:
            g.add(a.loc.off - f.frame - lo, a.width, a.signed)
        g.evidence["home"] += 1
        if any(w < 4 for u in g.members.values() for w, _ in u):
            g.evidence["subword"] += 1
            g.confidence = "high"
        g.note = "by value: a0-a3 stored to the home slots"
        out.append(g)
    for c in f.calls:
        for n, parts in c.packed:
            g = Group("param", image, f"{f.name}->{c.target:#010x}(a{n})", 0, 4)
            for _loc, w, sh in parts:
                g.add(sh // 8, w, False)
            g.evidence["packed"] += 1
            g.confidence = "medium"
            srcs = sorted({f"{loc.space}:{loc.off:#x}" for loc, _, _ in parts})
            g.note = "halves packed into one argument word from " + " ".join(srcs[:4])
            out.append(g)
    return out


# --- adapters ---------------------------------------------------------------------------------


def _root() -> Path:
    return Path(__file__).resolve().parent.parent


def _objdump(root: Path) -> str:
    return str(root / "bin/internal/binutils/objdump")


def image_symbols(root: Path, image: str) -> list[tuple[int, str]]:
    elf = root / "build/meson" / (image.replace("/", "+") + ".elf")
    lines = subprocess.run(
        [_objdump(root), "-t", str(elf)], capture_output=True, text=True, check=True
    ).stdout.splitlines()
    out = []
    for line in lines:
        parts = line.split()
        if len(parts) < 4 or not re.fullmatch(r"[0-9a-f]{8}", parts[0]):
            continue
        name = parts[-1]
        if (
            name.startswith((".", "LM", "_binary_", "__", "gcc2_", "$"))
            or name.endswith((".NON_MATCHING",))
            or name.endswith(("_START", "_END", "_VRAM", "_VRAM_END"))
        ):
            continue
        if " F " in line or name.startswith(("func_", "jtbl_")):
            continue
        out.append((int(parts[0], 16), name))
    return sorted(set(out))


def function_names(root: Path, image: str) -> dict[int, str]:
    elf = root / "build/meson" / (image.replace("/", "+") + ".elf")
    lines = subprocess.run(
        [_objdump(root), "-t", str(elf)], capture_output=True, text=True, check=True
    ).stdout.splitlines()
    out: dict[int, str] = {}
    for line in lines:
        parts = line.split()
        if (
            len(parts) >= 4
            and re.fullmatch(r"[0-9a-f]{8}", parts[0])
            and (" F " in line or parts[-1].startswith("func_"))
        ):
            out.setdefault(int(parts[0], 16), parts[-1])
    return out


def clang_layouts(root: Path, extra: list[str]) -> dict[str, Layout]:
    headers = sorted(
        str(p.relative_to(root / "include"))
        for p in (root / "include").rglob("*.h")
        if "psyq" not in p.parts or p.name in ("libgte.h", "libgpu.h", "libgs.h")
    )
    names: set[str] = set()
    for h in headers + extra:
        path = root / "include" / h if (root / "include" / h).exists() else root / h
        names |= _typedef_names(path.read_text(errors="replace"))
    source = ['#include "common.h"']
    source += [f'#include "{h}"' for h in headers if not h.startswith("psyq/")]
    source += ['#include "psyq/libgte.h"', '#include "psyq/libgpu.h"']
    source += [f'#include "{h}"' for h in extra]
    source += [f"struct __probe_{n} {{ {n} x; }};" for n in sorted(names)]
    with tempfile.TemporaryDirectory(prefix="aggregates-") as folder:
        path = Path(folder) / "probe.c"
        path.write_text("\n".join(source) + "\n")
        result = subprocess.run(
            [
                "clang",
                "--target=mipsel-unknown-elf",
                "-fsyntax-only",
                "-Wno-everything",
                "-ferror-limit=0",
                "-DM2CTX",
                "-DLANGUAGE_C",
                '-DASM_DIR="x"',
                "-Isrc",
                "-Iinclude",
                "-Iinclude/psyq",
                "-x",
                "c",
                str(path),
                "-Xclang",
                "-fdump-record-layouts-complete",
            ],
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
    return parse_layouts(result.stdout)


def prototypes(texts: list[str]) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for text in texts:
        for m in re.finditer(
            r"^[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\(([^()]*)\)\s*;", text, re.M
        ):
            params = [p.strip() for p in m.group(2).split(",")]
            types = []
            for p in params:
                t = (
                    re.sub(r"\b[A-Za-z_]\w*\s*$", "", p).strip()
                    if re.search(r"[\s\*]", p)
                    else p
                )
                types.append(" ".join(t.split()))
            out.setdefault(m.group(1), types)
    return out


@dataclass
class Tree:
    root: Path
    decls: dict[str, str]
    protos: dict[str, list[str]]
    layouts: dict[str, Layout]
    sources: dict[str, str] = field(default_factory=dict)

    def source(self, rel: str) -> str:
        if rel not in self.sources:
            try:
                self.sources[rel] = (self.root / rel).read_text(errors="replace")
            except OSError:
                self.sources[rel] = ""
        return self.sources[rel]

    def body(self, src: str | None, name: str) -> str | None:
        if not src:
            return None
        text = self.source(src)
        found = function_body(text, name)
        if found is not None:
            return found
        folder = Path(src).parent
        for inc in re.findall(r'#include\s+"([^"]+)"', text):
            for cand in (folder / inc, Path("src") / inc, Path("include") / inc):
                inner = self.source(str(cand))
                if inner and name in inner:
                    found = function_body(inner, name)
                    if found is not None:
                        return found
        return None


def load_tree(root: Path, extra_headers: list[str]) -> Tree:
    texts = []
    for pattern in ("include/**/*.h", "src/**/*.h", "src/**/*.c"):
        for p in root.glob(pattern):
            if "psyq" in p.parts and p.name not in (
                "libgte.h",
                "libgpu.h",
                "libgs.h",
                "libetc.h",
                "libcd.h",
                "libspu.h",
                "libsnd.h",
                "libapi.h",
                "memory.h",
                "strings.h",
            ):
                continue
            texts.append(p.read_text(errors="replace"))
    return Tree(
        root,
        c_declarations(texts),
        prototypes(texts),
        clang_layouts(root, extra_headers),
    )


def describe_decls(
    g: Group, symbols: list[tuple[int, str]], decls: dict[str, str]
) -> tuple[str, int]:
    """Name the declared symbols that cover the range; return the text and how many differ."""
    import bisect

    addrs = [a for a, _ in symbols]
    inside = set()
    for off in g.members:
        i = bisect.bisect_right(addrs, off) - 1
        if i >= 0:
            inside.add(symbols[i])
    i = bisect.bisect_left(addrs, g.start)
    while i < len(symbols) and symbols[i][0] < g.end:
        inside.add(symbols[i])
        i += 1
    names = []
    for a, n in sorted(inside):
        t = decls.get(n, "asm-only")
        names.append(f"{n}@{a:#x}:{t}")
    return " ".join(names[:8]) + (f" +{len(names) - 8}" if len(names) > 8 else ""), len(
        inside
    )


def covered(
    g: Group,
    symbols: list[tuple[int, str]],
    decls: dict[str, str],
    layouts: dict[str, Layout],
) -> bool:
    """True when one declared record or array already spans every member."""
    import bisect

    addrs = [a for a, _ in symbols]
    i = bisect.bisect_right(addrs, g.start) - 1
    if i < 0:
        return False
    a0, name = symbols[i]
    ctype = decls.get(name, "")
    if not ctype:
        return False
    j = bisect.bisect_right(addrs, max(g.members) if g.members else g.start) - 1
    if j != i:
        return False
    base = re.sub(r"\[.*", "", ctype).strip()
    is_array = "[" in ctype
    lay = layouts.get(base)
    if lay is not None:
        return True
    return is_array and (g.end - g.start) <= 0x10000


def analyse_image(tree: Tree, image: str, funcs) -> list[Group]:
    facts = [scan(f.name, f.addr, f.words) for f in funcs]
    by_name = {f.name: f for f in funcs}
    names = function_names(tree.root, image)
    symbols = image_symbols(tree.root, image)
    evidence = global_evidence(image, facts) + memory_call_evidence(facts, names)
    by_addr: dict[int, set[tuple[int, bool | None]]] = defaultdict(set)
    for fa in facts:
        for a in fa.accesses:
            if a.loc.space == "abs" and a.via in ("macro", "base"):
                by_addr[a.loc.off].add((a.width, a.signed))
    groups = []
    for g in merge_globals(image, evidence, by_addr):
        if covered(g, symbols, tree.decls, tree.layouts):
            continue
        g.decls, ndecl = describe_decls(g, symbols, tree.decls)
        import bisect

        addrs = [a for a, _ in symbols]
        i = bisect.bisect_right(addrs, g.start) - 1
        base = symbols[i][0] if i >= 0 and g.start - symbols[i][0] < 0x1000 else g.start
        g.owner = (
            symbols[i][1] if i >= 0 and symbols[i][0] == base else f"D_{g.start:08X}"
        )
        rel = {off - base: u for off, u in g.members.items()}
        g.fits = (
            fit(tree.layouts, rel, g.end - base, g.stride)
            if len(rel) >= 2 or g.stride
            else []
        )
        g.confidence = confidence(g)
        if ndecl >= 2:
            g.note = f"{ndecl} declarations in one object"
        g.start = base if base <= g.start else g.start
        groups.append(g)
    for fa in facts:
        groups += frame_groups(image, fa, tree.layouts, tree.protos, names)
        groups += param_groups(image, fa, tree.layouts)
    kept = []
    for g in groups:
        reader = g.owner.split("(")[0].split("->")[0]
        readers = g.readers or {reader}
        g.helpers = 0
        for r in readers:
            f = by_name.get(r)
            body = tree.body(f.src, r) if f else None
            if body:
                g.helpers += body.count("FAKE_")
        if g.kind == "global":
            if any(by_name[r].src for r in readers if r in by_name):
                kept.append(g)
            continue
        f = by_name.get(reader)
        if f is None or f.src is None:
            continue  # SDK library code: no C unit to change
        if reader not in tree.protos:
            found = prototypes([re.sub(r"\)\s*\{", ");", tree.source(f.src))]).get(
                reader
            )
            if found:
                tree.protos[reader] = found
        body = tree.body(f.src, reader) if f else None
        if g.kind == "local" and keep_local(g, body, tree.layouts):
            kept.append(g)
        elif g.kind == "param" and keep_param(
            g, body, tree.protos, names, tree.layouts
        ):
            kept.append(g)
    return kept


def _record_type(ctype: str, layouts: dict[str, Layout]) -> str | None:
    base = (
        re.sub(r"\b(const|volatile|struct|union)\b", "", ctype).replace("*", "").strip()
    )
    return (
        base
        if base in layouts or (base and base not in SCALARS and base[0].isupper())
        else None
    )


def keep_local(g: Group, body: str | None, layouts: dict[str, Layout]) -> bool:
    """Keep a frame record when the C has none there: no body yet, a stack pad, or only scalars."""
    if body is None:
        g.decls = "asm"
        return len(g.members) >= 2 or bool(g.evidence.get("passed"))
    locs = c_locals(body)
    pads = body.count("FAKE_STACK_PADS")
    g.decls = " ".join(f"{t} {n}{'&' if taken else ''}" for t, n, taken in locs[:10])
    records = {_record_type(t, layouts) for t, n, _ in locs} - {None}
    arrays = [n for _, n, _ in locs if "[" in n]
    passed_types = {t.split(":", 1)[1] for t in g.note.split("; ") if ":" in t}
    wanted = {_record_type(t, layouts) for t in passed_types} - {None}
    flags = []
    if pads:
        flags.append(f"FAKE_STACK_PADS x{pads}")
    if wanted and not wanted & records:
        flags.append(f"callee takes {','.join(sorted(wanted))}*, C has no such local")
    elif len(g.members) >= 2 and not records and not arrays:
        flags.append("C declares no record or array local")
    if not flags:
        return False
    g.evidence["c-side"] += 1
    g.note = "; ".join([g.note, *flags]) if g.note else "; ".join(flags)
    return True


def _params(body_owner: str, protos: dict[str, list[str]]) -> list[str]:
    return protos.get(body_owner, [])


def keep_param(
    g: Group,
    body: str | None,
    protos: dict[str, list[str]],
    names: dict[int, str],
    layouts: dict[str, Layout],
) -> bool:
    """Keep a parameter record when the prototype gives a scalar where the bytes show a record."""
    owner = g.owner
    if "->" in owner:
        callee_addr = int(owner.split("->")[1].split("(")[0], 16)
        callee = names.get(callee_addr, f"func_{callee_addr:08X}")
        n = int(owner.rsplit("(a", 1)[1].rstrip(")"))
        params = protos.get(callee, [])
        ptype = params[n] if n < len(params) else "?"
        g.owner = f"{owner.split('->')[0]}->{callee}(a{n})"
        g.decls = f"{callee} param {n}: {ptype}"
        return _record_type(ptype, layouts) is None or "*" in ptype
    func = owner.split("(")[0]
    params = protos.get(func, [])
    if "home a" in owner:
        n = int(owner.rsplit("a", 1)[1].rstrip(")"))
        ptype = params[n] if n < len(params) else "?"
        g.decls = f"param {n}: {ptype}"
        if not g.evidence.get("subword"):
            return False
        if any(_record_type(t, layouts) and "*" not in t for t in params):
            return False  # a record already passed by value spans the argument words
        return body is None or _record_type(ptype, layouts) is None or "*" in ptype
    n = int(owner.rsplit("(arg", 1)[1].rstrip(")"))
    ptype = params[n] if n < len(params) else "?"
    g.decls = f"param {n}: {ptype}" if body is not None else f"asm; param {n}: {ptype}"
    if body is None:
        return len(g.members) >= 3
    return _record_type(ptype, layouts) is None and ptype not in ("void*", "void *")


def _load_funcs(root: Path):
    sys.path.insert(0, str(root / "tools"))
    from bof3.source.index import load_index

    return load_index(root)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="verb", required=True)
    one = sub.add_parser("func", help="one function: TARGET@NAME or TARGET@0xADDR")
    one.add_argument("function")
    many = sub.add_parser("scan", help="every function of the matching images")
    many.add_argument(
        "--image", default="*", help="glob over target ids (default: all)"
    )
    many.add_argument("--tsv", type=Path, help="write the rows here (default: stdout)")
    many.add_argument("--jsonl", action="store_true", help="one JSON object per row")
    args = parser.parse_args(argv)
    root = _root()
    funcs = _load_funcs(root)
    if args.verb == "func":
        image, _, ident = args.function.partition("@")
        chosen = [
            f
            for f in funcs
            if f.image == image
            and (
                f.name == ident
                or ident.lower().startswith("0x")
                and f.addr == int(ident, 16)
            )
        ]
        if not chosen:
            print(f"aggregates: no function {args.function}", file=sys.stderr)
            return 2
        tree = load_tree(root, [])
        target = chosen[0]
        groups = analyse_image(tree, image, [f for f in funcs if f.image == image])
        mine = [
            g
            for g in groups
            if target.name in g.readers
            or g.owner.split("(")[0].split("->")[0] == target.name
        ]
        print("\t".join(HEADER))
        for g in mine:
            print("\t".join(row(g)))
        if not mine:
            print(f"aggregates: no record evidence in {target.name}", file=sys.stderr)
        return 0
    tree = load_tree(root, [])
    images = sorted({f.image for f in funcs if fnmatch.fnmatch(f.image, args.image)})
    by_image: dict[str, list] = defaultdict(list)
    for f in funcs:
        by_image[f.image].append(f)
    out = open(args.tsv, "w") if args.tsv else sys.stdout  # noqa: SIM115
    try:
        if not args.jsonl:
            print("\t".join(HEADER), file=out)
        for image in images:
            for g in analyse_image(tree, image, by_image[image]):
                r = row(g)
                if args.jsonl:
                    print(json.dumps(dict(zip(HEADER, r, strict=True))), file=out)
                else:
                    print("\t".join(r), file=out)
    finally:
        if out is not sys.stdout:
            out.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())

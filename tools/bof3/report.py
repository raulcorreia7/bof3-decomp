"""Classify how a candidate's instructions differ from retail, as text for ``match.sh --report``. Pure."""

from __future__ import annotations

import re
from collections import Counter

#: One listing row: address, mnemonic, operands.
Row = tuple[str, str, str]

_ROW = re.compile(r"\s*([0-9A-F]{8}):?\s+[0-9a-f]{8}\s+(\S+)\s*(.*)")
_REG = re.compile(r"\$\w+|\b(?:zero|at|[vk][01]|a[0-3]|t\d|s\d|gp|sp|fp|ra)\b")
_BRANCH = {
    "j",
    "b",
    "beq",
    "bne",
    "beqz",
    "bnez",
    "blez",
    "bgtz",
    "bltz",
    "bgez",
    "bal",
}
_FRAME = re.compile(r"\$?sp,\$?sp,(-?(?:0x)?[0-9a-fA-F]+)")


def parse(listing: str) -> list[Row]:
    """The rows of a ``match.sh`` disassembly file (``ADDR  WORD  mnemonic operands``)."""
    rows = []
    for line in listing.splitlines():
        found = _ROW.match(line)
        if found:
            rows.append((found[1], found[2], found[3].strip()))
    return rows


def kind(want: Row, got: Row) -> str:
    """Why two rows differ: opcode, register, branch target or immediate."""
    if want[1] != got[1]:
        return "opcode"
    if _REG.sub("R", want[2]) == _REG.sub("R", got[2]):
        return "register"
    if want[1] in _BRANCH or want[1] in {"jal", "jalr", "jr"}:
        return "branch target"
    return "immediate"


def frame(rows: list[Row]) -> str:
    """The stack frame size from the first ``addiu sp,sp,-N``."""
    for _, mnemonic, ops in rows:
        found = _FRAME.search(ops.replace(" ", ""))
        if mnemonic == "addiu" and found:
            return str(abs(int(found[1], 0)))
    return "none"


def _same(a: Row, b: Row) -> bool:
    return a[1:] == b[1:]


def diff(retail: list[Row], candidate: list[Row]) -> dict:
    """Counts of differing rows by kind, swapped neighbours, and the register map."""
    classes: Counter[str] = Counter()
    regs: Counter[tuple[str, str]] = Counter()
    swaps = 0
    first = None
    paired = min(len(retail), len(candidate))
    i = 0
    while i < paired:
        want, got = retail[i], candidate[i]
        if _same(want, got):
            i += 1
            continue
        first = first or (i, want, got)
        if (
            i + 1 < paired
            and _same(want, candidate[i + 1])
            and _same(retail[i + 1], got)
        ):
            swaps += 1
            i += 2
            continue
        k = kind(want, got)
        classes[k] += 1
        if k == "register":
            for a, b in zip(_REG.findall(want[2]), _REG.findall(got[2]), strict=False):
                if a != b:
                    regs[(a, b)] += 1
        i += 1
    if len(retail) != len(candidate):
        classes["missing" if len(candidate) < len(retail) else "extra"] += abs(
            len(retail) - len(candidate)
        )
        first = first or (paired, None, None)
    return {"classes": classes, "regs": regs, "swaps": swaps, "first": first}


_HELPER = re.compile(r"\bFAKE_[A-Z0-9_]+|\bregister\b[^;=]*\basm\s*\(")


def helpers(source: str, function: str) -> list[str]:
    """The ``FAKE_*`` helpers and ``register ... asm()`` pins in the body of ``function``."""
    found = re.search(rf"\b{re.escape(function)}\s*\([^;{{]*\)\s*{{", source)
    if not found:
        return []
    depth, end = 0, found.end() - 1
    for end in range(found.end() - 1, len(source)):
        depth += source[end] == "{"
        depth -= source[end] == "}"
        if depth == 0:
            break
    counts = Counter(
        m.group(0).split("(")[0].split()[0]
        for m in _HELPER.finditer(source[found.end() : end])
    )
    return [f"{name} x{n}" for name, n in sorted(counts.items())]


def render(
    status: str,
    retail: list[Row],
    candidate: list[Row],
    used: list[str],
    tried: list[str],
) -> str:
    """The report: facts first, then what the history says."""
    found = diff(retail, candidate)
    out = [f"status: {status}"]
    out.append(
        f"frame: retail {frame(retail)}, candidate {frame(candidate)}; "
        f"instructions: retail {len(retail)}, candidate {len(candidate)}"
    )
    first = found["first"]
    if first is None:
        out.append("first divergence: none")
    elif first[1] is None:
        out.append(f"first divergence: instruction {first[0] + 1}, one listing ends")
    else:
        i, want, got = first
        out.append(
            f"first divergence: instruction {i + 1} at {want[0]}: "
            f"retail {want[1]} {want[2]} | candidate {got[1]} {got[2]}"
        )
    parts = [f"{n} {name}" for name, n in sorted(found["classes"].items())]
    if found["swaps"]:
        parts.append(f"{found['swaps']} instruction order (swapped neighbours)")
    out.append("differences: " + (", ".join(parts) or "none"))
    if found["regs"]:
        pairs = ", ".join(
            f"{a}->{b} x{n}" for (a, b), n in sorted(found["regs"].items())
        )
        out.append(f"register map (retail->candidate): {pairs}")
    out.append("helpers: " + (", ".join(used) or "none"))
    out.append("attempts:" + ("" if tried else " none"))
    out.extend(f"  {note[:160]}" for note in tried)
    out.append("rules: .agents/skills/decomp/references/match.md")
    return "\n".join(out)


def main(argv: list[str]) -> int:
    """``python -m bof3.report STATUS RETAIL.txt CANDIDATE.txt SOURCE FUNCTION TARGET@ADDR``."""
    from pathlib import Path

    from bof3.adapters.attempts import PATH, read_lines
    from bof3.attempts import function_of, parse

    status, rfile, cfile, source, function, ref = argv
    tried = [parse(x).note for x in read_lines(Path(PATH)) if function_of(x) == ref][
        -3:
    ]
    text = Path(source).read_text(encoding="utf-8", errors="replace")
    print(
        render(
            status,
            parse_file(rfile),
            parse_file(cfile),
            helpers(text, function),
            tried,
        )
    )
    return 0


def parse_file(path: str) -> list[Row]:
    from pathlib import Path

    return parse(Path(path).read_text(encoding="utf-8"))


if __name__ == "__main__":
    import sys

    raise SystemExit(main(sys.argv[1:]))

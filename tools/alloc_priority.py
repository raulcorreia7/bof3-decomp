#!/usr/bin/env python3
"""List the values that live across a call, with allocator priority and final register.

    tools/alloc_priority.py SOURCE.c FUNCTION

Compiles the file with `tools/rtl_dump.sh` (`-dl -dg`) and prints pseudos live across a call.
Rows are grouped by allocation scope (`b<N>` or `all`). The displayed score is the one-word
global heuristic `floor(log2(uses)) * uses * 10000 / live length`, not a replay of local
allocation, multiword priority, register preferences or conflicts. Uses are already weighted.
The final location comes from `.greg`; the last column shows the first setter in `.lreg`.
"""

import argparse
import os
import re
import subprocess
import tempfile
from pathlib import Path

from bof3.core.paths import ROOT

SAVED_REGISTERS = {reg: f"s{i}" for i, reg in enumerate((*range(16, 24), 30))}
SETTER = re.compile(r"\(set \(reg(?:/\w)*:\w+ (\d+)\) ")
USAGE = re.compile(r"Register (\d+) used (\d+) times across (\d+) insns(.*?)\.\n", re.S)
BLOCK = re.compile(r"^ in block (\d+)")


def priority(uses, length):
    """Return the one-word approximation to GCC 2.7.2's global score."""
    return int((max(0, uses.bit_length() - 1) * uses) / max(1, length) * 10000)


def allocation_order(rows):
    """Group rows by scope, then sort by the displayed score and pseudo number."""
    return sorted(
        rows,
        key=lambda row: (
            row[3] is None,
            row[3] if row[3] is not None else 0,
            -priority(row[1], row[2]),
            row[0],
        ),
    )


def dump_part(path, function):
    """Return one function's part of a dump."""
    text = Path(path).read_text()
    start = text.find(f";; Function {function}\n")
    if start < 0:
        raise SystemExit(f"{path}: no dump for {function}")
    end = text.find("\n;; Function ", start + 1)
    return text[start:] if end < 0 else text[start:end]


def first_setters(local_alloc):
    """Index the first instruction setting each pseudo in one pass."""
    setters = {}
    for insn in local_alloc.split("\n\n"):
        line = " ".join(insn.split())
        for match in SETTER.finditer(line):
            if match[1] not in setters:
                setters[match[1]] = line[match.end() : match.end() + 60]
    return setters


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("source", help="C file, relative to the repository root")
    parser.add_argument("function")
    parser.add_argument(
        "--dumps", type=Path, help="read an existing -dlg snapshot instead of compiling"
    )
    args = parser.parse_args()
    if args.dumps is not None:
        report(args, args.dumps)
        return
    with tempfile.TemporaryDirectory(prefix="pri-") as out:
        subprocess.run(
            ["sh", str(ROOT / "tools/rtl_dump.sh"), args.source, "lg"],
            cwd=ROOT,
            env={**os.environ, "OUT": out},
            check=True,
            stdout=subprocess.DEVNULL,
        )
        report(args, out)


def report(args, out):
    """Print cross-call values from a paired local and global allocation dump."""
    name = os.path.basename(args.source)
    global_alloc = dump_part(f"{out}/{name}.greg", args.function)
    local_alloc = dump_part(f"{out}/{name}.lreg", args.function)
    rows = []
    for found in USAGE.finditer(local_alloc):
        pseudo, uses, length, rest = found.groups()
        if "crosses" not in rest:
            continue
        block = BLOCK.match(rest)
        rows.append(
            (int(pseudo), int(uses), int(length), int(block[1]) if block else None)
        )
    if not rows:
        return
    dispositions = re.search(r"Register dispositions:(.*?)\n\n", global_alloc, re.S)
    if not dispositions:
        raise SystemExit(f"{name}.greg: no register dispositions for {args.function}")
    hard = dict(re.findall(r"(\d+) in (\d+)", dispositions[1]))
    setters = first_setters(local_alloc)
    for pseudo, uses, length, block in allocation_order(rows):
        register = hard.get(str(pseudo))
        place = SAVED_REGISTERS.get(int(register), register) if register else "STACK"
        scope = f"b{block}" if block is not None else "all"
        print(
            f"{priority(uses, length):5d} {scope:<4} r{pseudo:<4} uses {uses:3d} len {length:4d}"
            f" -> {place:<5} {setters.get(str(pseudo), '')}"
        )


if __name__ == "__main__":
    main()

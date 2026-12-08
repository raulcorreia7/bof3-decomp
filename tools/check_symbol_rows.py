#!/usr/bin/env python3
"""Fail when an image references a readable name that no symbol row gives an address.

The retail data is not needed. Each source compiles as plain C (the `check-plain` flags) to assembly,
and the names its instructions and data words reference but its own text does not define are the
names the link must resolve. For an image (`emi/battle/battle/03`), every such name that none of its
sources defines, that is not an address name (`func_800AA8FC`, which spells its address) and that
its Splat layout does not define in assembly must be a row of an image table it links against: its
own, a resident image's or a layout owner's (`config/link.toml`). The link fails on any other name
with "has no address"; this finds it before the disc is involved.

SDK and kit functions need no exemption: the executable's table holds a row for each, and an
overlay links against it.

Usage: tools/check_symbol_rows.py [PLAIN_FLAGS] [JOBS]

PLAIN_FLAGS is CMake's plain-flags.txt (default build/cmake/plain-flags.txt); the build's
compile_commands.json beside it says which image each source belongs to. The results are cached
per preprocessed source in `~/.cache/bof3-cc/rows` (BOF3_CC_CACHE_DIR moves it; BOF3_CC_CACHE=0 turns
the cache off).
"""

from __future__ import annotations

import collections
import hashlib
import json
import os
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import check_sources
from bof3.core.io import repo_layout
from bof3.link import symbols
from bof3.resolve.layout import read_splat
from pre_hash import load_pre_hashes

COMPILER = Path("toolchains/gcc-2.7.2-psx")
BASE_INCLUDES = ("-Isrc", "-Iinclude", "-isystem", "include/psyq")
LABEL = re.compile(r"^([A-Za-z_]\w*):")
DEFINING = re.compile(r"^\s*\.(?:comm|lcomm|globl|extern)\s+([A-Za-z_]\w*)")
WORD_DIRECTIVES = (".word", ".gpword", ".dword", ".half", ".byte")
REGISTER = re.compile(r"\$\w+|%\w+|\b\d\w*")
IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
MNEMONIC_ONLY = frozenset({"nop"})


def parse_assembly(text: str) -> tuple[set[str], set[str]]:
    """Return the names an assembly listing references and the names it defines."""
    needed: set[str] = set()
    defined: set[str] = set()
    inline = False
    for line in text.splitlines():
        marker = line.strip()
        if marker == "#APP":
            inline = True
        elif marker == "#NO_APP":
            inline = False
        if inline or line.lstrip().startswith("#"):
            continue
        label = LABEL.match(line)
        if label:
            defined.add(label[1])
            line = line[label.end() :]
        directive = DEFINING.match(line)
        if directive:
            if ".globl" not in line and ".extern" not in line:
                defined.add(directive[1])
            continue
        parts = line.split(None, 1)
        if len(parts) < 2:
            continue
        op, operands = parts
        if op.startswith("."):
            if op not in WORD_DIRECTIVES:
                continue
        elif op.startswith("#") or op == ".def":
            continue
        operands = operands.split("#", 1)[0]
        needed.update(IDENTIFIER.findall(REGISTER.sub(" ", operands)))
    return needed - defined, defined


def unit_names(
    root: Path,
    tool: str,
    flags: list[str],
    cache: Path | None,
    source: str,
    includes: tuple[str, ...],
    pre_hash: str | None = None,
) -> tuple[set[str], set[str]]:
    """Return (needed, defined) of one source, from the cache when its preprocessed text is known."""
    cc = [str(root / COMPILER / "gcc"), f"-B{root / COMPILER}/"]
    args = [*flags, *includes, source]
    key = None
    if cache is not None:
        if pre_hash is not None and includes == (f"-I{Path(source).parent}",):
            key = hashlib.sha1(
                f"rows2\0{tool}\0{' '.join(flags)}\0{pre_hash}".encode()
            ).hexdigest()
        else:
            pre = subprocess.run(
                [*cc, "-E", *args], check=False, capture_output=True, cwd=root
            )
            pre_sha = hashlib.sha1(pre.stdout).hexdigest()
            key = hashlib.sha1(
                f"rows2\0{tool}\0{' '.join(flags)}\0{pre_sha}".encode()
            ).hexdigest()
        hit = cache / key
        if hit.is_file() and hit.stat().st_size:
            stored = json.loads(hit.read_text())
            hit.touch()
            return set(stored["needed"]), set(stored["defined"])
    made = subprocess.run(
        [*cc, "-S", "-o", "-", *args],
        check=False,
        capture_output=True,
        text=True,
        cwd=root,
    )
    if made.returncode != 0:
        raise SystemExit(f"check-symbol-rows: {source} does not compile\n{made.stderr}")
    needed, defined = parse_assembly(made.stdout)
    if key is not None and cache is not None:
        (cache / key).write_text(
            json.dumps({"needed": sorted(needed), "defined": sorted(defined)})
        )
    return needed, defined


def build_units(database: Path, root: Path) -> list[tuple[str, str, tuple[str, ...]]]:
    """Return (image, source, include flags) of every game source CMake builds, as the build compiles it."""
    if not database.is_file():
        units_file = database.parent / "units.tsv"
        if units_file.is_file():
            found = set()
            for row in units_file.read_text(encoding="utf-8").splitlines():
                if not row:
                    continue
                image, source, _ = row.split("\t", 2)
                inc = f"-I{Path(source).parent}"
                includes = () if inc in BASE_INCLUDES else (inc,)
                found.add((image, source, includes))
            return sorted(found)
    found = set()
    for entry in json.loads(database.read_text()):
        if not entry["file"].endswith(".c") or not entry["output"].startswith("src+"):
            continue
        words = (
            entry["arguments"]
            if "arguments" in entry
            else shlex.split(entry["command"])
        )
        asm = next(w for w in words if w.startswith("-DASM_DIR="))
        parts = asm.split("=", 1)[1].strip('"').split("/")
        image = "/".join(parts[parts[0] == "build" :][1:]).removesuffix("/hand")
        includes = tuple(
            w
            for w in words
            if w.startswith("-I")
            and not w.startswith(("-I/", "-Wa"))
            and w not in BASE_INCLUDES
        )
        source = os.path.relpath(Path(entry["directory"]) / entry["file"], root)
        found.add((image, source, includes))
    return sorted(found)


def missing_rows(
    root: Path, units: dict[tuple[str, str], tuple[set[str], set[str]]]
) -> list[tuple[str, str, str]]:
    """Return (image, name, source) for every name an image needs and cannot link."""
    by_image: dict[str, list[str]] = collections.defaultdict(list)
    for image, source in units:
        by_image[image].append(source)
    problems = []
    for target, sources in sorted(by_image.items()):
        defined: set[str] = set()
        splat = root / "config" / target / "splat.yaml"
        if splat.is_file():
            defined |= check_sources.layout_names(read_splat(splat)[1])
        for source in sources:
            defined |= units[(target, source)][1]
        rows: set[str] = set()
        for owner in symbols.link_owners(root, target):
            rows.update(entry.name for entry in symbols.target_rows(root, owner))
        reported: set[str] = set()
        for source in sorted(sources):
            for name in sorted(units[(target, source)][0] - defined - rows):
                if name not in reported and symbols.address_of(name) is None:
                    reported.add(name)
                    problems.append((target, name, source))
    return problems


def main(argv: list[str]) -> int:
    root = repo_layout().root
    flag_file = Path(argv[0] if argv else root / "build/cmake/plain-flags.txt")
    jobs = (
        int(argv[1])
        if len(argv) > 1
        else (
            int(os.environ.get("HEAVY_JOBS", 0)) or max(1, (os.cpu_count() or 4) // 4)
        )
    )
    if not (root / COMPILER / "gcc").is_file() or not flag_file.is_file():
        print(
            "check-symbol-rows: the compiler or plain-flags.txt is missing; run tools/setup.sh",
            file=sys.stderr,
        )
        return 1
    flags = [f for f in flag_file.read_text().split() if f != "-gcoff"]
    tool = hashlib.sha1(
        (root / COMPILER / "gcc").read_bytes() + (root / COMPILER / "cc1").read_bytes()
    ).hexdigest()
    cache = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache = (
            Path(os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc"))
            / "rows"
        )
        cache.mkdir(parents=True, exist_ok=True)
    built = build_units(flag_file.parent / "compile_commands.json", root)
    pre_hashes = load_pre_hashes("psx") if cache is not None else {}
    with ThreadPoolExecutor(jobs) as pool:
        results = list(
            pool.map(
                lambda u: unit_names(
                    root, tool, flags, cache, u[1], u[2], pre_hashes.get(u[1])
                ),
                built,
            )
        )
    units = {
        (image, source): names
        for (image, source, _), names in zip(built, results, strict=True)
    }
    sources = {source for _, source in units}
    problems = missing_rows(root, units)
    for target, name, source in problems:
        print(
            f"{target}: {name} (needed by {source}) has no row; add it to config/symbols/{target.replace('/', '+')}.toml"
        )
    if problems:
        return 1
    print(
        f"check-symbol-rows: {len(sources)} sources, every name they reference has a row or a definition"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

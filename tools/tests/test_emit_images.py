from __future__ import annotations

import json
import re
import struct
from pathlib import Path

import pytest

from bof3.core.io import repo_layout
from build.emit_images import headers

ROOT = Path(repo_layout().root)
ELF_DIR = ROOT / "build/cmake"
STT_FUNC, STB_WEAK, SHF_EXEC, SHN_ABS = 2, 2, 4, 0xFFF1
FUNC = re.compile(r"^FUNC\(0x([0-9A-F]+), 0x([0-9A-F]+), (\w+)\)$", re.MULTILINE)
DATA = re.compile(r"^DATA\(0x([0-9A-F]+), (\w+)\)$", re.MULTILINE)
IMAGE = re.compile(
    r'^IMAGE\("([^"]+)", "([^"]*)", 0x([0-9A-F]+), 0x([0-9A-F]+)\)$', re.MULTILINE
)

pytestmark = pytest.mark.slow


def elf_symbols(path: Path) -> tuple[int, dict[int, tuple[str, int]], dict[str, int]]:
    """Return the lowest section address, the code symbols by address and every symbol's value."""
    blob = path.read_bytes()
    (shoff,) = struct.unpack_from("<I", blob, 0x20)
    entsize, count = struct.unpack_from("<HH", blob, 0x2E)
    sections = [
        struct.unpack_from("<10I", blob, shoff + i * entsize) for i in range(count)
    ]
    load = min(s[3] for s in sections if s[2] & 2 and s[5])
    code: dict[int, tuple[str, int]] = {}
    values: dict[str, int] = {}
    for table in (s for s in sections if s[1] == 2):
        names = sections[table[6]][4]
        for at in range(table[4], table[4] + table[5], 16):
            name, value, size, info, _, index = struct.unpack_from("<IIIBBH", blob, at)
            text = blob[names + name : blob.index(b"\0", names + name)].decode()
            values.setdefault(text, value)
            if (
                info & 0xF != STT_FUNC
                or index == 0
                or (info >> 4 == STB_WEAK and not size)
            ):
                continue
            inside = [
                s for s in sections if s[2] & SHF_EXEC and s[3] <= value < s[3] + s[5]
            ]
            if (
                index == SHN_ABS
                and inside
                or index < count
                and sections[index][2] & SHF_EXEC
            ):
                code[value] = (text, size)
    return load, code, values


def library_ranges(target: str) -> list[tuple[int, int]]:
    out = []
    for line in (ROOT / "config/sdk/library-units.jsonl").read_text().splitlines():
        row = json.loads(line)
        image, _, address = row["id"].partition("@")
        if image == target:
            out.append((int(address, 16), int(address, 16) + row.get("size", 0)))
    return out


@pytest.fixture(scope="module")
def emitted() -> dict[str, str]:
    return headers(ROOT)


def test_every_image_has_one_header_that_names_it(emitted: dict[str, str]) -> None:
    assert len(emitted) > 400
    for target, text in emitted.items():
        image = IMAGE.match(text)
        assert image and image[1] == target and int(image[3], 16) < int(image[4], 16)
        starts = [int(a, 16) for a, _, _ in FUNC.findall(text)]
        assert starts == sorted(set(starts))


@pytest.mark.skipif(
    not (ELF_DIR / "exe+slus_004_22.elf").is_file(),
    reason="needs the images built from the disc",
)
def test_the_headers_equal_the_linked_images(emitted: dict[str, str]) -> None:
    problems = []
    for target, text in emitted.items():
        elf = ELF_DIR / f"{target.replace('/', '+')}.elf"
        if not elf.is_file():
            continue
        load, code, values = elf_symbols(elf)
        library = library_ranges(target)
        mine = {
            int(a, 16): (n, int(s, 16))
            for a, s, n in FUNC.findall(text)
            if not any(lo <= int(a, 16) < hi for lo, hi in library)
        }
        code = {
            a: v for a, v in code.items() if not any(lo <= a < hi for lo, hi in library)
        }
        if int(IMAGE.match(text)[3], 16) != load:
            problems.append(f"{target}: load address")
        for address in sorted(set(code) | set(mine)):
            want, got = code.get(address), mine.get(address)
            if (
                want is None
                or got is None
                or want[0] != got[0]
                or want[1]
                and want[1] != got[1]
            ):
                problems.append(
                    f"{target} 0x{address:08X}: linked {want}, emitted {got}"
                )
        for address, name in DATA.findall(text):
            if values.get(name, int(address, 16)) != int(address, 16):
                problems.append(
                    f"{target} {name}: linked 0x{values[name]:08X}, emitted {address}"
                )
    assert not problems, "\n".join(problems[:40])

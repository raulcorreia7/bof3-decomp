"""The memory seam (include/psx/mem.h): PSX_ADDR is the only place a PS1 absolute address becomes a pointer."""

from __future__ import annotations

import re
import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-w",
    "-DHAND_ASM_MODEL=1",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/psyq",
]
TRANSLATE = "-DPSX_ADDR(a)=(test_translate(a))"
LITERAL_CAST = re.compile(r"\(\s*[A-Za-z_][\w\s]*\*+\s*\)\s*\(?\s*0[xX]8[0-9A-Fa-f]{7}")
SAMPLE = [
    "src/overlays/area/area085/13/area085_13.c",
    "src/overlays/area/area111/13/area111_13.c",
    "src/overlays/battle/battle/15/battle_enemy_roster.c",
    "src/engine/area/map/area_width.c",
    "src/engine/sys/boot/boot.c",
]
pytestmark = pytest.mark.skipif(shutil.which("gcc") is None, reason="no host gcc")


def preprocess(source: str, *extra: str) -> str:
    cmd = [*FLAGS, f"-I{Path(source).parent}", *extra, "-E", "-P", source]
    return subprocess.run(
        cmd, cwd=ROOT, capture_output=True, text=True, check=True
    ).stdout


def test_each_absolute_macro_goes_through_the_hook_and_field_does_not(
    tmp_path: Path,
) -> None:
    unit = tmp_path / "seam.c"
    unit.write_text(
        '#include "psx/mem.h"\n#include "psx/hw_extra.h"\n'
        "u32 mem(void) { return MEM(u32, 0x800E4000u); }\n"
        "u8* ptr(void) { return MEM_PTR(u8, 0x800E4000u); }\n"
        "u8* kernel(void) { return KERNEL_RAM(0u); }\n"
        "u32 sp(void) { return SP_REF(u32, 0x20u) + *SP_PTR(u32, 0x24u); }\n"
        "u32 hw(void) { return HW_REF(u32, 0x1F801070u); }\n"
        "u32 field(u8* base) { return FIELD(u32, base, 4u) + *FIELD_PTR(u32, base, 8u); }\n"
    )
    out = subprocess.run(
        [*FLAGS, TRANSLATE, "-E", "-P", str(unit)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    body = {
        m.group(1): m.group(2)
        for m in re.finditer(
            r"\b(\w+)\(\w*(?:\s*\*?\s*\w+)?\)\s*\{(.*?)\}",
            out[out.index("u32 mem") :],
            re.S,
        )
    }
    for name in ("mem", "ptr", "kernel", "sp", "hw"):
        assert "test_translate(" in body[name], name
    assert "test_translate(" not in body["field"]
    assert not LITERAL_CAST.search(out)


@pytest.mark.parametrize("source", SAMPLE)
def test_no_literal_to_pointer_cast_is_left_outside_the_hook(source: str) -> None:
    out = preprocess(source, TRANSLATE)
    assert "test_translate(" in out
    assert LITERAL_CAST.findall(out) == []

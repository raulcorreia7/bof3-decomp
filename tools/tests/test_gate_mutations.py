"""The gate rejects each rule break: one tree, one committed mutation per row, the real checker script."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

TOOLS = Path(__file__).resolve().parents[1]
SRC, EXE = "src/overlays/test/arc/00/a.c", "src/engine/slus/f.c"
SPLAT = (
    "segments:\n  - type: code\n    start: 0\n    subsegments:\n      - [0x0, c, a]\n"
)
BASE = {
    SRC: "",
    EXE: "MATCH void Old_Name(void) {\n}\n",
    "config/emi/test/arc/00/splat.yaml": SPLAT,
    "config/symbols/exe+slus_004_22.toml": '["exe/slus_004_22"]\nOld_Name = { addr = 0x80010000 }\n',
    "config/attempts.jsonl": "",
}
TREE = ["sh", "check_tree.sh"]
NAMES = ["python3", "check_names.py", "--diff"]
MATCHES = ["python3", "check_matches.py"]
MARKERS = ["python3", "check_markers.py", "--diff"]
DRAFT = "#ifdef NON_MATCHING\nvoid func_801D0000(void) {}\n#endif\n"
# name: (file, its new text, checker, text the rejection prints)
MUTATIONS = {
    "raw address": (SRC, "u32 x = 0x801D933C;\n", TREE, "raw address"),
    "asm label": (SRC, 'extern u8 x_byte __asm__("x");\n', TREE, "asm label"),
    "FIELD offset": (SRC, "u8 v = FIELD(u8, b, 0x4u);\n", NAMES, "FIELD()"),
    "SP_REF offset": (SRC, "u8 v = SP_REF(u8, 0x4u);\n", NAMES, "SP_REF()"),
    "MATCH to asm": (EXE, 'INCLUDE_ASM("x", Old_Name);\n', MATCHES, "Old_Name"),
    "draft without attempt": (SRC, DRAFT, MARKERS, "attempts.jsonl"),
}


@pytest.mark.parametrize("name", MUTATIONS)
def test_the_gate_rejects(tmp_path: Path, name: str) -> None:
    path, text, checker, message = MUTATIONS[name]
    ignore = shutil.ignore_patterns("tests", "bof3-tools", "__pycache__")
    shutil.copytree(TOOLS, tmp_path / "tools", ignore=ignore)
    git = ["git", "-c", "user.name=t", "-c", "user.email=t@t"]

    def commit(files: dict[str, str]) -> None:
        for file, body in files.items():
            (tmp_path / file).parent.mkdir(parents=True, exist_ok=True)
            (tmp_path / file).write_text(body)
        for args in (["add", "-A"], ["commit", "-qm", name]):
            subprocess.run([*git, *args], cwd=tmp_path, check=True, capture_output=True)

    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    commit(BASE)
    commit({path: text})
    cmd = [*checker, "HEAD~1", *(["HEAD"] if checker is MATCHES else [])]
    cmd[1] = f"tools/{cmd[1]}"
    run = subprocess.run(cmd, cwd=tmp_path, capture_output=True, text=True, check=False)
    out = run.stdout + run.stderr
    assert run.returncode != 0 and message in out, out

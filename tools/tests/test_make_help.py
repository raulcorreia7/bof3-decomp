"""The README Commands table names exactly the targets `make help` lists."""

import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def test_readme_commands_match_make_help():
    out = subprocess.run(
        ["make", "-s", "help"], cwd=ROOT, capture_output=True, text=True, check=True
    ).stdout
    listed = set(re.findall(r"^  ([a-z][\w<>-]*) ", out, re.M))
    readme = (ROOT / "README.md").read_text()
    table = readme.split("## Commands")[1].split("\n## ")[0]
    documented = set(re.findall(r"^\| `make ([\w<>-]+)", table, re.M))
    assert listed == documented

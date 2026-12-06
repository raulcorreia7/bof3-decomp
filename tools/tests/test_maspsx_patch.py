"""tools/patches/maspsx-delay-nop.patch: a branch on a division result keeps its delay-slot nop."""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "third_party/maspsx"))

from maspsx import MaspsxProcessor  # noqa: E402


def expand(user: str) -> list[str]:
    lines = ["div\t$2,$5,$4", user, "multu\t$4,$8", "addu\t$6,$6,-1", ".L1:"]
    out = MaspsxProcessor(lines, expand_div=True).process_lines()
    return [line.split("#")[0].strip() for line in out if not line.startswith("#")]


def test_branch_on_the_quotient_keeps_its_delay_nop() -> None:
    out = expand("bgtz\t$2,.L1")
    at = out.index("bgtz\t$2,.L1")
    assert out[at + 1 : at + 3] == ["nop", "multu\t$4,$8"]


def test_other_instruction_after_the_quotient_gets_no_extra_nop() -> None:
    out = expand("addu\t$7,$2,$2")
    at = out.index("addu\t$7,$2,$2")
    assert out[at + 1] == "multu\t$4,$8"

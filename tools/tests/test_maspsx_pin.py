"""The pinned third_party/maspsx keeps the delay-slot nop of a branch on a division result."""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "third_party/maspsx"))

from maspsx import MaspsxProcessor  # noqa: E402


def test_branch_on_the_quotient_keeps_its_delay_nop() -> None:
    lines = ["div\t$2,$5,$4", "bgtz\t$2,.L1", "multu\t$4,$8", "addu\t$6,$6,-1", ".L1:"]
    out = MaspsxProcessor(lines, expand_div=True).process_lines()
    out = [line.split("#")[0].strip() for line in out if not line.startswith("#")]
    at = out.index("bgtz\t$2,.L1")
    assert out[at + 1 : at + 3] == ["nop", "multu\t$4,$8"]

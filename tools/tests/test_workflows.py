from __future__ import annotations

import yaml

from bof3.core.io import repo_layout


def test_github_workflows_are_valid_and_release_is_draft_only() -> None:
    wf_dir = repo_layout().root / ".github/workflows"
    for name in ("ci.yml", "pr.yml", "release.yml"):
        doc = yaml.safe_load((wf_dir / name).read_text(encoding="utf-8"))
        assert isinstance(doc, dict), name
    ci = yaml.safe_load((wf_dir / "ci.yml").read_text(encoding="utf-8"))
    assert "concurrency" in ci
    assert ci["concurrency"]["cancel-in-progress"]
    rel_text = (wf_dir / "release.yml").read_text(encoding="utf-8")
    rel = yaml.safe_load(rel_text)
    triggers = rel[True] if True in rel else rel["on"]
    assert "pull_request" not in triggers
    assert "workflow_dispatch" in triggers
    assert triggers["workflow_dispatch"]["inputs"]["publish_draft"]["default"] is False
    assert "--draft" in rel_text

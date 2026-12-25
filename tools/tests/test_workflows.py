from __future__ import annotations

import os
import subprocess
from pathlib import Path

import yaml

from bof3.core.io import repo_layout


def test_github_workflows_are_valid_and_release_is_manual_only() -> None:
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
    assert "push" not in triggers
    assert "workflow_dispatch" in triggers
    assert triggers["workflow_dispatch"] is None or not triggers[
        "workflow_dispatch"
    ].get("inputs")
    assert "gh release" not in rel_text
    assert rel["jobs"]["package"]["needs"] == ["ci"]
    assert "tools/setup.sh" not in rel_text
    assert "native-smoke" not in rel_text


def test_parallel_ci_always_validates_docs_and_splits_jobs() -> None:
    path = repo_layout().root / ".github/workflows/ci.yml"
    doc = yaml.safe_load(path.read_text(encoding="utf-8"))
    triggers = doc.get("on", doc.get(True))
    assert "paths-ignore" not in triggers["pull_request"]
    assert triggers["pull_request"]["types"] == ["labeled", "synchronize", "reopened"]
    assert "workflow_dispatch" in triggers and "workflow_call" in triggers

    changes_job = doc["jobs"]["changes"]
    assert "github.event_name != 'pull_request'" in changes_job["if"]
    assert (
        "contains(github.event.pull_request.labels.*.name, 'ci')" in changes_job["if"]
    )
    changes = next(s for s in changes_job["steps"] if s.get("id") == "changes")
    assert "ci_changes.py" in changes["run"]
    assert "github.event.pull_request.base.sha" in changes["env"]["BASE"]
    assert "github.event.before" in changes["env"]["BASE"]

    for job_name in ("checks", "native", "tests"):
        assert doc["jobs"][job_name]["needs"] == ["changes"]

    checks_steps = doc["jobs"]["checks"]["steps"]
    dprint_action = next(s for s in checks_steps if "dprint/check@" in str(s))
    assert dprint_action.get("if") == "runner.environment != 'self-hosted'"
    dprint_local = next(
        s
        for s in checks_steps
        if s.get("name") == "Check formatting with the preinstalled dprint"
    )
    assert dprint_local.get("if") == "runner.environment == 'self-hosted'"
    assert "docs_only" not in dprint_local["if"]
    no_sdk = next(s for s in checks_steps if "No SDK object in the tree" in str(s))
    assert "if" not in no_sdk

    native_job = doc["jobs"]["native"]
    assert native_job["env"]["CMAKE_ARGS"] == "-DBOF3_DECOMP_NATIVE_BUNDLE=ARCHIVE"
    assert "docs_only != 'true'" in native_job["if"]

    tests_job = doc["jobs"]["tests"]
    assert "docs_only != 'true'" in tests_job["if"]
    assert "-n auto --dist worksteal" in str(tests_job["steps"])


def test_no_fast_path_if_classifier_is_missing_empty_or_fails(tmp_path: Path) -> None:
    path = repo_layout().root / ".github/workflows/ci.yml"
    doc = yaml.safe_load(path.read_text(encoding="utf-8"))
    steps = doc["jobs"]["changes"]["steps"]
    script = next(s["run"] for s in steps if s.get("id") == "changes")
    classifier = tmp_path / "tools/checks/ci_changes.py"
    classifier.parent.mkdir(parents=True)
    output = tmp_path / "output"
    env = {**os.environ, "GITHUB_OUTPUT": str(output), "BASE": "a" * 40}
    for contents in (None, "", 'print("docs")\nraise SystemExit(1)'):
        if contents is not None:
            classifier.write_text(contents, encoding="utf-8")
        subprocess.run(["bash", "-ec", script], cwd=tmp_path, env=env, check=True)
    assert output.read_text().splitlines() == ["docs_only=false"] * 3

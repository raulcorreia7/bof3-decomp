"""Pre-push gate and GitHub workflow checks."""

from __future__ import annotations

import os
import shutil
import subprocess
from pathlib import Path

import yaml

from bof3.core.io import repo_layout

TOOLS = Path(__file__).resolve().parents[1]
REPO = TOOLS.parent
STUB = "#!/bin/sh\nexit 0\n"
BASE_HEADER = "typedef struct Unit { int x; } Unit;\nextern Unit *g_Thing;\n"
MAIN_HEADER = (
    "typedef struct Unit { int x; } Unit;\nextern Unit *g_Thing;\nextern int g_Other;\n"
)
BAD_HEADER = "typedef struct Unit { int x; } Unit;\nstatic int bad = 0x1F800010;\n"


def git(repo: Path, *args: str) -> None:
    subprocess.run(
        ["git", "-c", "user.name=t", "-c", "user.email=t@t", *args],
        cwd=repo,
        check=True,
        capture_output=True,
    )


def make_repo(tmp_path: Path, header: str = BASE_HEADER) -> Path:
    """A repo with the real tools; HEAD is a branch that is behind main."""
    repo = tmp_path / "repo"
    (repo / "bin").mkdir(parents=True)
    shutil.copytree(
        TOOLS,
        repo / "tools",
        ignore=shutil.ignore_patterns("tests", "__pycache__", "bof3-tools"),
    )
    shutil.copytree(REPO / "bin" / "internal", repo / "bin" / "internal")
    for path in (
        "config/kept",
        "config/symbols",
        "exports",
        "src",
        "include",
        "docs",
        "build/cmake",
    ):
        (repo / path).mkdir(parents=True)
    (repo / "include/thing.h").write_text(header)
    (repo / "exports/port_manifest.json").write_text(
        "{\n"
        '  "addr_data_symbols":[],\n'
        '  "aliases":{},\n'
        '  "code_trampolines":[],\n'
        '  "data_only_overlays":[],\n'
        '  "grown_struct_layouts":{},\n'
        '  "images":[],\n'
        '  "overlay_slots":{},\n'
        '  "schema":"bof3.port-manifest/v1",\n'
        '  "sdk_names":[]\n'
        "}\n"
    )
    (repo / ".gitignore").write_text("__pycache__/\nbuild/\n")
    stubs = tmp_path / "stubs"
    stubs.mkdir()
    for name in ("ninja", "cmake", "ctest"):
        (stubs / name).write_text(STUB)
        (stubs / name).chmod(0o755)
    git(repo, "init", "-q", "-b", "main")
    git(repo, "add", "-A")
    git(repo, "commit", "-qm", "base")
    git(repo, "checkout", "-qb", "work")
    return repo


def env(tmp_path: Path) -> dict[str, str]:
    return {
        **os.environ,
        "GITHUB_ACTIONS": "",
        "PATH": f"{tmp_path / 'stubs'}:{os.environ['PATH']}",
        "CLANG_FORMAT": "true",
        "RUFF": "true",
        "PYRIGHT": "true",
        "DPRINT": "true",
        "SHELLCHECK": "true",
    }


def pre_push(repo: Path, tmp_path: Path) -> subprocess.CompletedProcess:
    return subprocess.run(
        ["sh", "tools/pre_push.sh", "main"],
        cwd=repo,
        env=env(tmp_path),
        capture_output=True,
        text=True,
        check=False,
    )


def test_a_branch_behind_main_passes(tmp_path: Path) -> None:
    repo = make_repo(tmp_path, BASE_HEADER)
    git(repo, "checkout", "-q", "main")
    (repo / "include/thing.h").write_text(MAIN_HEADER)
    git(repo, "commit", "-qam", "extend header on main")
    git(repo, "checkout", "-q", "work")

    result = pre_push(repo, tmp_path)
    assert result.returncode == 0, result.stdout + result.stderr
    assert "ok    check-tree" in result.stdout
    assert (repo / "build/pre-push/check-tree.rc").read_text().strip() == "0"


def test_a_branch_that_adds_a_raw_address_fails(tmp_path: Path) -> None:
    repo = make_repo(tmp_path, BASE_HEADER)
    (repo / "include/thing.h").write_text(BAD_HEADER)
    git(repo, "commit", "-qam", "add raw address")

    result = pre_push(repo, tmp_path)
    assert "FAIL  check-tree" in result.stdout
    assert (repo / "build/pre-push/check-tree.rc").read_text().strip() == "1"
    assert "--- FAIL check-tree (last 80 lines) ---" in result.stdout


def test_uncommitted_work_fails_instead_of_passing_unchecked(tmp_path: Path) -> None:
    repo = make_repo(tmp_path, BASE_HEADER)
    (repo / "include/thing.h").write_text(BAD_HEADER)

    result = pre_push(repo, tmp_path)
    assert result.returncode == 1
    assert "uncommitted changes" in result.stderr


def test_readme_table_matches_gate() -> None:
    gate = [
        row.split("|")
        for row in (TOOLS / "gate.txt").read_text().splitlines()
        if row and not row.startswith("#")
    ]
    section = (
        (TOOLS / "README.md").read_text().split("## Pre-push")[1].split("\n## ")[0]
    )
    cells = [
        [c.strip().strip("`") for c in ln.split("|")]
        for ln in section.splitlines()
        if ln.startswith("| `")
    ]
    rows = [[c[1], c[3]] for c in cells]
    assert rows == [[name, needs] for name, needs, *_ in gate]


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
    assert triggers["pull_request"]["types"] == [
        "opened",
        "synchronize",
        "reopened",
        "labeled",
    ]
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
    assert "if" not in dprint_action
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
    env_map = {**os.environ, "GITHUB_OUTPUT": str(output), "BASE": "a" * 40}
    for contents in (None, "", 'print("docs")\nraise SystemExit(1)'):
        if contents is not None:
            classifier.write_text(contents, encoding="utf-8")
        subprocess.run(["bash", "-ec", script], cwd=tmp_path, env=env_map, check=True)
    assert output.read_text().splitlines() == ["docs_only=false"] * 3

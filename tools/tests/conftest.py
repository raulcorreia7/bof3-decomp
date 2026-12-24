from pathlib import Path

import pytest


@pytest.fixture(autouse=True)
def no_pull_request_body(monkeypatch: pytest.MonkeyPatch) -> None:
    """Tests read waiver lines from the commits they make, whatever CI exported."""
    monkeypatch.delenv("PR_BODY", raising=False)


@pytest.fixture(scope="session")
def host_psyq_headers(tmp_path_factory: pytest.TempPathFactory) -> Path:
    """Generate the rewritten host PsyQ header tree once per test session."""
    from bof3.core.paths import ROOT
    from build.native import emit_host_psyq_headers

    return emit_host_psyq_headers(ROOT, tmp_path_factory.mktemp("host-psyq"))

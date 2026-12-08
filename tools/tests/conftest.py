import pytest


@pytest.fixture(autouse=True)
def no_pull_request_body(monkeypatch: pytest.MonkeyPatch) -> None:
    """Tests read waiver lines from the commits they make, whatever CI exported."""
    monkeypatch.delenv("PR_BODY", raising=False)

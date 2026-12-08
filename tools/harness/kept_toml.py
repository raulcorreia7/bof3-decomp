"""Read a `config/kept/<gate>.toml`: a list of `[[kept]]` entries, one exception each."""

from __future__ import annotations

import tomllib


def entries(
    text: str, path: str, required: tuple[str, ...]
) -> tuple[list[dict], list[str]]:
    """Return the entries that name every key in `required` with a reason, and the faults of the rest."""
    good: list[dict] = []
    bad: list[str] = []
    for entry in tomllib.loads(text).get("kept", []):
        missing = [k for k in required if k != "reason" and k not in entry]
        if missing:
            bad.append(f"{path}: entry without {', '.join(missing)}: {entry}")
        elif not str(entry.get("reason", "")).strip():
            bad.append(f"{path}: no reason: {entry}")
        else:
            good.append(entry)
    return good, bad

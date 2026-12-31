"""TOML-backed target manifests."""

from __future__ import annotations

import os
import re
import stat
import tomllib
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

from bof3.core.io import is_safe_relative_path
from bof3.resolve.ids import (
    TargetId,
    normalize_target_id,
    shipped_disc_id,
)
from bof3.resolve.layout import splat_facts

_LOAD_ADDRESS_MIN = 0x80000000
_LOAD_ADDRESS_MAX = 0x80200000
#: Target identity is the folder id plus the layout; a manifest may not restate it.
_DERIVED_KEYS = frozenset(
    {"schema", "id", "disc_id", "type", "binary", "splat", "load_address"}
)


class ManifestPathError(ValueError):
    """A manifest path failed lexical relative-path validation."""


@dataclass(frozen=True)
class SectionPlacement:
    function: int
    section: str
    address: int
    size: int


@dataclass(frozen=True)
class CopyOverlay:
    """A disc entry whose payload is this target's payload, byte for byte."""

    target: TargetId
    disc_id: str


@dataclass(frozen=True)
class TargetManifest:
    id: TargetId
    disc_id: str
    type: str
    source_dir: str
    binary: str
    splat: str
    load_address: int
    section_placements: dict[int, tuple[SectionPlacement, ...]] = field(
        default_factory=dict
    )
    copies: tuple[CopyOverlay, ...] = ()
    #: Sources outside ``source_dir`` that the image's ``c`` rows name, relative to the repository.
    outside_sources: tuple[str, ...] = ()

    def __post_init__(self) -> None:
        if self.type not in {"executable", "emi"}:
            raise ValueError(f"unsupported target type: {self.type}")
        if self.copies and self.type != "emi":
            raise ValueError("only EMI targets may declare copy payloads")


def _load_toml(path: Path) -> dict[str, Any]:
    _validate_manifest_path(path)
    flags = os.O_RDONLY | getattr(os, "O_CLOEXEC", 0) | getattr(os, "O_NOFOLLOW", 0)
    descriptor = os.open(path, flags)
    try:
        if not stat.S_ISREG(os.fstat(descriptor).st_mode):
            raise ValueError(f"target manifest is not a regular file: {path}")
        with os.fdopen(descriptor, "rb") as stream:
            descriptor = -1
            return tomllib.load(stream)
    finally:
        if descriptor >= 0:
            os.close(descriptor)


def _validate_path_components(path: Path, *, leaf_directory: bool) -> bool:
    """Check every existing path component without following symlinks."""
    candidate = path if path.is_absolute() else Path.cwd() / path
    current = Path(candidate.anchor)
    parts = candidate.parts[1:]
    for index, part in enumerate(parts):
        current /= part
        try:
            result = os.lstat(current)
        except FileNotFoundError:
            return False
        except OSError as exc:
            raise ManifestPathError(f"cannot inspect manifest path: {path}") from exc
        if stat.S_ISLNK(result.st_mode):
            raise ManifestPathError(f"symlink is not allowed in manifest path: {path}")
        is_leaf = index == len(parts) - 1
        if not is_leaf and not stat.S_ISDIR(result.st_mode):
            raise ManifestPathError(f"manifest parent is not a directory: {path}")
        if is_leaf:
            expected = (
                stat.S_ISDIR(result.st_mode)
                if leaf_directory
                else stat.S_ISREG(result.st_mode)
            )
            if not expected:
                kind = "directory" if leaf_directory else "regular file"
                raise ManifestPathError(f"manifest path is not a {kind}: {path}")
    return True


def _validate_manifest_path(path: Path) -> None:
    _validate_path_components(path, leaf_directory=False)


def _validate_manifest_directory(path: Path) -> bool:
    return _validate_path_components(path, leaf_directory=True)


def _stat_stamp(result: os.stat_result) -> tuple[int, int, int, int]:
    return (
        result.st_ino,
        stat.S_IFMT(result.st_mode),
        result.st_mtime_ns,
        result.st_size,
    )


def _splat_paths(directory: Path) -> tuple[Path, ...]:
    """Return every ``config/**/splat.yaml``, sorted, refusing symlinks."""
    pending = [directory]
    manifests: list[Path] = []
    while pending:
        current = pending.pop()
        before = os.lstat(current)
        if stat.S_ISLNK(before.st_mode) or not stat.S_ISDIR(before.st_mode):
            raise ManifestPathError(f"layout parent is not a directory: {current}")
        try:
            with os.scandir(current) as iterator:
                entries = sorted(iterator, key=lambda entry: entry.name.encode("utf-8"))
                for entry in entries:
                    path = Path(entry.path)
                    result = os.lstat(path)
                    if stat.S_ISLNK(result.st_mode):
                        raise ManifestPathError(
                            f"symlink is not allowed in config tree: {path}"
                        )
                    if stat.S_ISDIR(result.st_mode):
                        pending.append(path)
                    elif entry.name == "splat.yaml":
                        if not stat.S_ISREG(result.st_mode):
                            raise ManifestPathError(
                                f"layout is not a regular file: {path}"
                            )
                        manifests.append(path)
        except ManifestPathError:
            raise
        except OSError as exc:
            raise ManifestPathError(f"cannot enumerate config tree: {current}") from exc
        try:
            after = os.lstat(current)
        except OSError as exc:
            raise ManifestPathError(
                f"cannot revalidate config tree: {current}"
            ) from exc
        if _stat_stamp(before) != _stat_stamp(after):
            raise ManifestPathError(
                f"config directory changed while reading: {current}"
            )
    return tuple(sorted(manifests, key=lambda path: path.as_posix().encode("utf-8")))


def _load_optional_toml(path: Path) -> dict[str, Any]:
    """Return one optional ``target.toml``, or an empty document when it is absent."""
    if path.is_file():
        return _load_toml(path)
    _validate_manifest_directory(path.parent)
    return {}


def _manifest_path(value: object, label: str, path: Path) -> str:
    if not is_safe_relative_path(value):
        raise ManifestPathError(f"invalid {label} path in {path}")
    return value


def _load_address(value: object, path: Path) -> int:
    if type(value) is not int:
        raise ValueError(f"load_address must be a TOML integer in {path}")
    if not _LOAD_ADDRESS_MIN <= value < _LOAD_ADDRESS_MAX or value % 4:
        raise ValueError(
            f"load_address is outside the aligned PSX load range in {path}"
        )
    return value


def _parse_copies(raw: dict[str, Any], caller: TargetId) -> tuple[CopyOverlay, ...]:
    """Parse the byte-identical disc entries that reuse this target's sources."""
    values = raw.get("copies", [])
    if not isinstance(values, list):
        raise ValueError("copies must be an array of disc id strings")
    copies: list[CopyOverlay] = []
    seen: set[str] = set()
    for value in values:
        if not isinstance(value, str):
            raise ValueError("copy entry must be a disc id string")
        disc_id = value
        target = normalize_target_id(disc_id)
        if target.type != "emi":
            raise ValueError(f"invalid copy target: {disc_id}")
        if target.value == caller.value:
            raise ValueError(f"copy cannot reference its own entry: {target.value}")
        if target.value in seen:
            raise ValueError(f"duplicate copy target: {target.value}")
        seen.add(target.value)
        copies.append(CopyOverlay(target=target, disc_id=disc_id))
    return tuple(copies)


def _validate_copies(manifests: dict[str, TargetManifest]) -> None:
    """A copy keeps its own identity: one declaring owner per copy, never a target."""
    owners: dict[str, str] = {}
    for manifest in manifests.values():
        for copy in manifest.copies:
            if copy.target.value in manifests:
                raise ValueError(
                    f"copy target is a configured target: {copy.target.value}"
                )
            owner = owners.get(copy.target.value)
            if owner is not None:
                raise ValueError(
                    f"duplicate copy target {copy.target.value}: "
                    f"{owner} and {manifest.id.value}"
                )
            owners[copy.target.value] = manifest.id.value


def _parse_target_manifest(path: Path, target_id: TargetId) -> TargetManifest:
    """Parse one target's optional ``target.toml`` and derive its identity."""
    raw = _load_optional_toml(path)
    stale = raw.keys() & _DERIVED_KEYS
    if stale:
        raise ValueError(
            f"target manifest restates derived fields {sorted(stale)}: {path}"
        )
    try:
        facts = splat_facts(path.parent / "splat.yaml")
    except (OSError, ValueError) as exc:
        raise ValueError(f"cannot read the target layout {path.parent}: {exc}") from exc

    matching = raw.get("matching", {})
    if not isinstance(matching, dict):
        raise ValueError(f"matching must be a table in {path}")
    raw_placements = matching.get("section_placements", [])
    if not isinstance(raw_placements, list):
        raise ValueError(f"matching.section_placements must be an array in {path}")
    placements: dict[int, list[SectionPlacement]] = {}
    seen_placements: set[tuple[int, str]] = set()
    for value in raw_placements:
        if not isinstance(value, dict):
            raise ValueError(f"matching section placement must be a table in {path}")
        try:
            placement = SectionPlacement(
                function=int(value["function"]),
                section=str(value["section"]),
                address=int(value["address"]),
                size=int(value["size"]),
            )
        except (KeyError, TypeError, ValueError) as exc:
            raise ValueError(f"invalid matching section placement in {path}") from exc
        key = (placement.function, placement.section)
        if not re.fullmatch(r"\.[A-Za-z0-9_.]+", placement.section):
            raise ValueError(f"invalid matching section name: {placement.section}")
        if placement.function % 4 or placement.address % 4:
            raise ValueError("matching function and section addresses must be aligned")
        if placement.size <= 0:
            raise ValueError("matching section placement size must be positive")
        if key in seen_placements:
            raise ValueError(
                f"duplicate matching section placement: {placement.function:#x} "
                f"{placement.section}"
            )
        seen_placements.add(key)
        placements.setdefault(placement.function, []).append(placement)

    load_address = _load_address(facts.load_address, path)
    try:
        manifest = TargetManifest(
            id=target_id,
            disc_id=shipped_disc_id(target_id),
            type=target_id.type,
            source_dir=_manifest_path(facts.source_dir, "source_dir", path),
            binary=_manifest_path(facts.binary, "binary", path),
            splat=f"config/{target_id.value}/splat.yaml",
            load_address=load_address,
            section_placements={
                function: tuple(values) for function, values in placements.items()
            },
            copies=_parse_copies(raw, target_id),
            outside_sources=facts.outside,
        )
    except ManifestPathError:
        raise
    except (KeyError, TypeError, ValueError) as exc:
        raise ValueError(f"invalid target manifest in {path}: {exc}") from exc
    return manifest


def _validate_section_placements(root: Path, manifest: TargetManifest) -> None:
    binary_path = root / manifest.binary
    if not binary_path.is_file():
        return
    target_end = manifest.load_address + binary_path.stat().st_size
    for values in manifest.section_placements.values():
        for placement in values:
            if not (
                manifest.load_address <= placement.function < target_end
                and manifest.load_address <= placement.address
                and placement.address + placement.size <= target_end
            ):
                raise ValueError(
                    f"matching section placement outside target {manifest.id.value}: "
                    f"{placement.section} at {placement.address:#x}"
                )


def load_target_manifest(path: Path, *, root: Path, target: str) -> TargetManifest:
    """Parse one target's optional ``target.toml`` and validate it against the tree."""
    target_id = normalize_target_id(target)
    manifest = _parse_target_manifest(Path(path), target_id)
    _validate_section_placements(Path(root), manifest)
    return manifest


_MANIFESTS_CACHE: dict[str, tuple[int, dict[str, TargetManifest]]] = {}


def source_dir(root: Path, target: str) -> Path:
    """Return the folder that holds a target's sources, as its layout names it."""
    from bof3.resolve.ids import source_folder

    manifest = load_target_manifests(root).get(target)
    if manifest is not None:
        return Path(root) / manifest.source_dir
    return Path(root) / "src" / source_folder(target)


def _dir_stamp(directory: Path) -> int | None:
    try:
        return directory.stat().st_mtime_ns
    except OSError:
        return None


def load_target_manifests(root: Path) -> dict[str, TargetManifest]:
    """Load and validate every target under ``config/``, keyed by target id."""
    from bof3.core.paths import CONFIG

    root = Path(root)
    directory = root / CONFIG
    if not directory.is_dir():
        return {}
    key = str(root.resolve())
    stamp = _dir_stamp(directory)
    cached = _MANIFESTS_CACHE.get(key)
    if cached is not None and cached[0] == stamp:
        return dict(cached[1])

    parsed: dict[str, TargetManifest] = {}
    for path in _splat_paths(directory):
        target = path.parent.relative_to(directory).as_posix()
        manifest = load_target_manifest(
            path.parent / "target.toml", root=root, target=target
        )
        if manifest.id.value != target:
            raise ValueError(
                f"target ID {manifest.id.value!r} does not match path {target!r}"
            )
        if manifest.id.value in parsed:
            raise ValueError(f"duplicate target: {manifest.id.value}")
        parsed[manifest.id.value] = manifest
    _validate_copies(parsed)
    if stamp is not None:
        _MANIFESTS_CACHE[key] = (stamp, dict(parsed))
    return parsed

#!/usr/bin/env python3
"""Rename a symbol everywhere it lives.

tools/symbol.py rename OLD NEW [--image IMAGE...] [--local | --scope PATH...] [--source TEXT]
                       [--type T] [--size N] [--dry-run]
"""

from __future__ import annotations

import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

import argparse
import subprocess

from bof3.adapters.cli import run_main
from bof3.errors import SymbolError
from bof3.symbols import symtab
from bof3.symbols.context import Context
from bof3.symbols.rename import RenameRequest, rename


def _rename(ctx: Context, args: argparse.Namespace) -> int:
    done = rename(ctx, RenameRequest(
        args.old, args.new, args.image, args.local, args.scope, args.source, args.type, args.size, args.dry_run,
    ))  # fmt: skip
    if done.applied:
        print(f"renamed {args.old} -> {args.new} in {len(done.files)} files")
    else:
        print("\n".join(done.files))
    return 0


def main(argv: list[str] | None = None, ctx: Context | None = None) -> int:
    """Run one verb."""
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    verbs = parser.add_subparsers(dest="verb", required=True)
    sub = verbs.add_parser("rename", help="rename a function or global")
    sub.add_argument("old")
    sub.add_argument("new")
    sub.add_argument(
        "--image",
        action="append",
        help="a symbols.toml table, such as emi/battle/battle/03; repeat it per image",
    )
    sub.add_argument(
        "--local",
        action="store_true",
        help="only this image's src/ and config/ folders",
    )
    sub.add_argument("--scope", nargs="+", help="only these paths")
    sub.add_argument("--source", help="a description (required for an address name)")
    sub.add_argument("--type")
    sub.add_argument("--size")
    sub.add_argument(
        "--dry-run", action="store_true", help="list the files; change nothing"
    )
    sub.set_defaults(run=_rename)
    args = parser.parse_args(argv)
    try:
        return args.run(ctx or Context(), args)
    except (symtab.SymtabError, OSError) as error:
        raise SymbolError(f"symbol: {error}") from None
    except subprocess.CalledProcessError as error:
        raise SymbolError(
            f"symbol: {error.stderr.strip() if error.stderr else error}"
        ) from None


if __name__ == "__main__":
    raise SystemExit(run_main(main))

#!/bin/sh
# `check-plain`: every C source compiles as plain C, without MATCHING. The
# matching helpers in include/match/match.h compile away there, so this proves
# the sources do not depend on them. A source whose plain preprocessed text has
# compiled before is skipped, so a header change recompiles only its users and
# every worktree shares the result.
#
#   tools/check_plain.sh FLAGS [JOBS]    FLAGS is `meson setup`'s plain-flags.txt
#                                        JOBS defaults to HEAVY_JOBS, else nproc/4
#
# The keys are empty files in `~/.cache/bof3-cc/plain`, one per preprocessed
# text; BOF3_CC_CACHE_DIR moves the cache and BOF3_CC_CACHE=0 turns the skip off.
set -eu
case "${1:-}" in
-h | --help) sed -n '2,12p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
cd "$(dirname "$0")/.."
exec python3 tools/check_plain.py "$@"

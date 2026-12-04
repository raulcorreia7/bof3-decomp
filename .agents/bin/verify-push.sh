#!/bin/sh
# verify-push.sh <pr> <branch> [worktree]: verify the worktree's HEAD (uncached build, header probes, report, gate) and push it to the PR branch.
set -eu
# shellcheck source=lib.sh
. "$(dirname "$0")/lib.sh"
n=${1:?usage: verify-push.sh <pr> <branch> [worktree]}
branch=${2:?usage: verify-push.sh <pr> <branch> [worktree]}
enter_worktree "${3:-}"
if git grep -qE "^(<<<<<<<|>>>>>>>) " -- src include tools config; then
	echo "conflict markers present"
	exit 1
fi
verify_tree || die "#$n: $CHECK | $GATE"
meson compile -C build/meson report >|build/pr-report.log 2>&1 || die "#$n: report failed"
echo "#$n | $CHECK | $GATE"
git push -q "$REMOTE" "HEAD:$branch" && echo "#$n pushed"

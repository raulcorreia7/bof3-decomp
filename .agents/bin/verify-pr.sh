#!/bin/sh
# verify-pr.sh [--merge] <number> [worktree]: verify a PR against main; only --merge lands it.
set -eu
# shellcheck source=lib.sh
. "$(dirname "$0")/lib.sh"
merge=false
if [ "${1:-}" = --merge ]; then merge=true; shift; fi
n=${1:?usage: verify-pr.sh [--merge] <number> [worktree]}
enter_worktree "${2:-}"
[ -z "$(git status --porcelain)" ] || die "verification worktree is dirty"
git fetch -q "$REMOTE"
base=$(git rev-parse "$REMOTE/main")
git fetch -q "$REMOTE" "pull/$n/head"
head=$(git rev-parse FETCH_HEAD)
git checkout -q --detach "$head"
if ! git merge -q --no-edit "$base"; then
	git rev-parse -q --verify MERGE_HEAD >/dev/null && git merge --abort
	die "#$n could not merge with main"
fi
verify_tree || die "#$n: $CHECK | $GATE"
python3 tools/check_markers.py || die "#$n: marker check failed"
expected=$(gh pr view "$n" -R "$REPO" --json headRefOid,baseRefName,baseRefOid --jq '[.headRefOid,.baseRefName,.baseRefOid] | join(" ")')
[ "$expected" = "$head main $base" ] || die "#$n: head or target changed"
echo "#$n verified $head | $CHECK | $GATE"
if "$merge"; then
	gh pr checks "$n" -R "$REPO" --required
	gh pr merge "$n" -R "$REPO" --squash --match-head-commit "$head"
fi

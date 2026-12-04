#!/bin/sh
# fix-conflicts.sh <pr> <branch> <rename|theirs> [worktree]: re-merge main into a conflicting own PR, verify, push.
#   rename: conflicted files take main's version, then the PR's own `Renamed: old -> new` lines are reapplied
#   theirs: conflicting hunks take main's side (for comment-only PRs: main's code wins, the trim is lost there)
set -eu
# shellcheck source=lib.sh
. "$(dirname "$0")/lib.sh"
n=${1:?usage: fix-conflicts.sh <pr> <branch> <rename|theirs> [worktree]}
branch=${2:?}
mode=${3:?}
case $mode in rename | theirs) ;; *) die "expected rename or theirs" ;; esac
enter_worktree "${4:-}"
[ -z "$(git status --porcelain)" ] || die "repair worktree is dirty"
git fetch -q "$REMOTE"
git checkout -q --detach "$REMOTE/$branch"
if [ "$mode" = theirs ]; then
	git merge --no-commit -X theirs "$REMOTE/main"
else
	git log --format=%B "$REMOTE/main..$REMOTE/$branch" | sed -n 's/^Renamed: *\([A-Za-z_0-9]*\) *-> *\([A-Za-z_0-9]*\).*/\1 \2/p' | sort -u >|build/renames.map
	echo "#$n rename pairs: $(wc -l <build/renames.map)"
	if ! git merge --no-commit "$REMOTE/main"; then
		git rev-parse -q --verify MERGE_HEAD >/dev/null || die "merge failed before conflict resolution"
	fi
	git diff --name-only --diff-filter=U >|build/conf.txt
	echo "#$n conflicted files: $(wc -l <build/conf.txt)"
	while read -r f; do
		[ -n "$f" ] || continue
		if git cat-file -e "$REMOTE/main:$f" 2>/dev/null; then
			git checkout --theirs -- "$f"
		else
			git rm -q -- "$f" 2>/dev/null
			continue
		fi
		python3 "$DECOMP/.agents/bin/rename-map.py" build/renames.map "$f" >/dev/null 2>&1
		git add -- "$f"
	done <build/conf.txt
fi
left=$(git diff --name-only --diff-filter=U)
if [ -n "$left" ]; then
	echo "#$n: still conflicted"
	echo "$left" | head -5
	git merge --abort
	exit 1
fi
meson compile -C build/meson format >/dev/null 2>&1
git add -A
if git rev-parse -q --verify MERGE_HEAD >/dev/null || ! git diff --cached --quiet; then
	git_as commit -q -m "Merge main"
fi
echo "#$n diff vs main: $(git diff --stat "$REMOTE/main" | tail -1)"
verify_tree || die "#$n: $CHECK | $GATE"
echo "#$n | $CHECK | $GATE"
git push -q "$REMOTE" "HEAD:$branch" && echo "#$n pushed"

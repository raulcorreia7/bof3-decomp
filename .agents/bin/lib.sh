# Prelude of the decomp coordinator scripts: `. "$(dirname "$0")/lib.sh"`. Sets ROOT and DECOMP.
# ROOT is the workspace that holds the decomp worktrees; DECOMP is this checkout.
# shellcheck shell=sh
# shellcheck disable=SC2034
DECOMP=$(cd "$(dirname "$0")/../.." && pwd)
ROOT=$(cd "$DECOMP/.." && pwd)
REPO=raulcorreia7/bof3-decomp
REMOTE=public

die() {
	echo "$(basename "$0"): $*" >&2
	exit 1
}

# enter_worktree [dir]: cd into the decomp worktree: the argument, else $VERIFY_WT, else .worktrees/verify.
enter_worktree() {
	cd "${1:-${VERIFY_WT:-$ROOT/.worktrees/verify}}" || die "no worktree"
	[ -d build/meson ] || die "$PWD has no build/meson"
}

git_as() {
	git -c user.name='Raúl Correia' -c user.email=19838093+raulcorreia7@users.noreply.github.com "$@"
}

# verify_tree: header probes, the uncached image check and the gate on the current tree.
# Sets CHECK and GATE for the caller even when a command fails.
verify_tree() {
	CHECK="no verified images"
	GATE="pre-push failed: build/gate.log"
	BOF3_CC_CACHE=0 tools/pre_push.sh "$REMOTE/main" >|build/gate.log 2>&1 || return 1
	# Pre-push permits disc-free builds. The coordinator must see both checks in this run.
	for check in check check-headers; do
		grep -qx "ok    $check" build/gate.log || { echo "missing $check" >&2; return 1; }
	done
	CHECK=$(grep -E '^check: [1-9][0-9]* images match$' build/pre-push/check.log) || return 1
	GATE=$(grep -E '^pre-push: all checks passed against ' build/gate.log) || return 1
}

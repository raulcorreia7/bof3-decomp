# shellcheck shell=sh
# Sourced by tools/pre_push.sh and tools/check_asm.sh: pick the ref a branch is compared with.

# Print the newest of public/main, origin/main and main (the one the others are ancestors of); print nothing when none exists.
# A ref at HEAD itself is skipped while another exists: work committed on main compares with the remote main, not with
# itself (which would compare nothing).
newest_base_ref() {
	_ref=
	_head=$(git rev-parse --verify --quiet HEAD)
	for _candidate in refs/remotes/public/main refs/remotes/origin/main main; do
		_commit=$(git rev-parse --verify --quiet "$_candidate^{commit}") || continue
		if [ "$_commit" = "$_head" ] && { [ "$_candidate" != main ] || [ -n "$_ref" ]; }; then continue; fi
		if [ -z "$_ref" ] || git merge-base --is-ancestor "$_ref" "$_candidate"; then
			_ref=$_candidate
		fi
	done
	printf '%s\n' "$_ref"
}

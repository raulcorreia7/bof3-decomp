#!/bin/sh
# Run every local pre-push check from tools/gate.txt with live duration logging; exit 1 when any fails.
#
#   tools/pre_push.sh [BASE_REF]          or    cmake --build build/cmake --target pre-push
#
# BASE_REF defaults to the newest of public/main, origin/main and main (compared via merge base).
# Each check writes build/pre-push/<check>.log and .rc; only failing logs are printed at the end.
set -u
case "${1:-}" in
-h | --help) sed -n '2,7p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
cd "$(dirname "$0")/.." || exit 2
[ -d "$PWD/.venv/bin" ] && PATH="$PWD/.venv/bin:$PATH"
export PATH

dirty=$(git status --porcelain --ignore-submodules) || exit 2
if [ -n "$dirty" ]; then
	printf '%s\n' "$dirty" | head -n 5 >&2
	echo "pre-push: uncommitted changes; commit them first, the checks compare commits" >&2
	exit 1
fi

bld=${BUILD_DIR:-build/cmake}
logs=build/pre-push
mkdir -p "$logs"
rm -f "$logs"/*.rc "$logs"/*.log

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

ref=${1:-}
if [ -z "$ref" ]; then
	ref=$(newest_base_ref)
fi
[ -n "$ref" ] || { echo "pre-push: no public/main or origin/main to compare with" >&2; exit 1; }

base=$(git merge-base "$ref" HEAD 2>/dev/null) || base=$ref
base_short=$(git rev-parse --short "$base" 2>/dev/null || printf '%s' "$base")

host_cpus=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
if [ -n "${HEAVY_JOBS:-}" ]; then
	jobs=$HEAVY_JOBS
elif [ -n "${BOF3_MAX_JOBS:-}" ] && [ "$BOF3_MAX_JOBS" -lt "$host_cpus" ] 2>/dev/null; then
	jobs=$BOF3_MAX_JOBS
else
	jobs=$host_cpus
fi
[ "$jobs" -ge 1 ] 2>/dev/null || jobs=1
export HEAVY_JOBS="$jobs" ref base bld logs

par_jobs=$jobs
inner_jobs=1
if [ "$jobs" -ge 16 ]; then
	par_jobs=$((jobs / 4))
	inner_jobs=4
elif [ "$jobs" -ge 4 ]; then
	par_jobs=$((jobs / 2))
	inner_jobs=2
fi
if [ "$par_jobs" -gt 8 ]; then
	par_jobs=8
fi

have_check=false
ninja -C "$bld" -t targets all 2>/dev/null | grep -q '^check:' && have_check=true
have_compiler=false
[ -x toolchains/gcc-2.7.2-psx/gcc ] && have_compiler=true

names=""
chain=""
skipped=0
par_file=$(mktemp)
trap 'rm -f "$par_file"' EXIT

while IFS='|' read -r name needs run _ cmd; do
	case $name in '' | '#'*) continue ;; esac
	case $needs in
	disc) $have_check || { echo "skip  $name (no disc)"; skipped=$((skipped + 1)); continue; } ;;
	compiler) $have_compiler || { echo "skip  $name (no gcc-2.7.2-psx)"; skipped=$((skipped + 1)); continue; } ;;
	esac
	names="$names $name"
	if [ "$run" = chain ]; then
		chain="$chain$name|$cmd
"
	else
		printf '%s|%s\0' "$name" "$cmd" >>"$par_file"
	fi
done <tools/gate.txt

run_one() {
	name=$1
	cmd=$2
	t0=$(date +%s)
	sh -c "$cmd" </dev/null >"$logs/$name.log" 2>&1
	rc=$?
	dt=$(($(date +%s) - t0))
	echo "$rc" >"$logs/$name.rc"
	if [ "$rc" -eq 0 ]; then
		printf 'ok    %s (%ss)\n' "$name" "$dt"
	else
		last=$(grep -v '^INFO' "$logs/$name.log" | tail -n 1)
		printf 'FAIL  %s (%ss, rc=%s): %s\n' "$name" "$dt" "$rc" "$last"
	fi
}

total_t0=$(date +%s)
printf 'pre-push: base=%s ref=%s bld=%s jobs=%s (par=%s inner=%s)\n' \
	"$base_short" "$ref" "$bld" "$jobs" "$par_jobs" "$inner_jobs"

printf '%s' "$chain" | while IFS='|' read -r name cmd; do
	[ -n "$name" ] || continue
	run_one "$name" "$cmd"
done

if [ -s "$par_file" ]; then
	HEAVY_JOBS="$inner_jobs" xargs -0 -P "$par_jobs" -I{} sh -c '
		name=${1%%|*}
		cmd=${1#*|}
		t0=$(date +%s)
		sh -c "$cmd" </dev/null >"$logs/$name.log" 2>&1
		rc=$?
		dt=$(($(date +%s) - t0))
		echo "$rc" >"$logs/$name.rc"
		if [ "$rc" -eq 0 ]; then
			printf "ok    %s (%ss)\n" "$name" "$dt"
		else
			last=$(grep -v "^INFO" "$logs/$name.log" | tail -n 1)
			printf "FAIL  %s (%ss, rc=%s): %s\n" "$name" "$dt" "$rc" "$last"
		fi
	' _ {} <"$par_file"
fi

passed=0
failed=0
failed_names=""
for name in $names; do
	if [ "$(cat "$logs/$name.rc" 2>/dev/null)" = 0 ]; then
		passed=$((passed + 1))
	else
		failed=$((failed + 1))
		failed_names="$failed_names $name"
	fi
done

total=$((passed + failed))
elapsed=$(($(date +%s) - total_t0))
if [ "$failed" -eq 0 ]; then
	printf 'pre-push: %s/%s passed (%s skipped) in %ss against %s\n' \
		"$passed" "$total" "$skipped" "$elapsed" "$ref"
	exit 0
fi

printf 'pre-push: %s/%s failed (%s skipped) in %ss against %s\n' \
	"$failed" "$total" "$skipped" "$elapsed" "$ref"
for name in $failed_names; do
	if [ "${GITHUB_ACTIONS:-}" = "true" ]; then
		printf '::group::FAIL %s\n' "$name"
		tail -n 80 "$logs/$name.log"
		printf '::endgroup::\n'
	else
		printf '\n--- FAIL %s (last 80 lines) ---\n' "$name"
		tail -n 80 "$logs/$name.log"
	fi
done
exit 1

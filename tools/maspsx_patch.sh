#!/bin/sh
# Apply tools/patches/maspsx-*.patch to third_party/maspsx; safe to run again.
#
#   tools/maspsx_patch.sh [--check]     --check only reports whether every patch is applied
set -eu
cd "$(dirname "$0")/.."
status=0
for patch in tools/patches/maspsx-*.patch; do
	if patch -p1 -R --dry-run -s -d third_party/maspsx -i "$PWD/$patch" >/dev/null 2>&1; then
		continue
	elif [ "${1:-}" = --check ]; then
		echo "maspsx: $patch is not applied; run tools/setup.sh" >&2
		status=1
	else
		patch -p1 -s -d third_party/maspsx -i "$PWD/$patch"
		echo "maspsx: applied $patch"
	fi
done
exit $status

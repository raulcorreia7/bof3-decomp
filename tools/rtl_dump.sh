#!/bin/sh
# Print what GCC 2.7.2 decided for one C file, pass by pass, from its own dumps.
#
#   tools/rtl_dump.sh <c file> [letters] [function]
#
# Letters are GCC's -d flags (default lg): l local allocation (.lreg: each pseudo's uses, live
# length and hard register), g global allocation and reload (.greg: allocation order, conflicts,
# spills), L loop (.loop: what moves out of each loop and why, induction values), S scheduling,
# R the second scheduling pass, c combine, s cse, j jump. With a function name it prints that
# function's summary; raw dumps stay in $OUT. Use a fresh directory for each trial.
set -eu
case "${1:-}" in
'' | -h | --help) sed -n '2,10p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
f=$1
d=${2:-lg}
fn=${3:-}
OUT=${OUT:-$(mktemp -d "${TMPDIR:-/tmp}/rtl.XXXXXX")}
mkdir -p "$OUT"
R=$(cd "$(dirname "$0")/.." && pwd)
G=$R/toolchains/gcc-2.7.2-psx
OUT=$(cd "$OUT" && pwd)
cd "$R"
case $f in /*) ;; *) f=$R/$f ;; esac
for prior in "$OUT/${f##*/}".* "$OUT/out.s"; do
	[ ! -e "$prior" ] || { echo "rtl: $prior exists; use a fresh OUT" >&2; exit 1; }
done
(cd "$OUT" && COMPILER_PATH=$(dirname "$(readlink -f "$G/gcc")") "$G/gcc" -DTARGET_PSX=1 -DNON_MATCHING \
	-I"$R/src" -I"$R/include" -isystem "$R/include/psyq" -G0 -funsigned-char -msoft-float -gcoff \
	'-DASM_DIR="x"' -I"$(dirname "$f")" -O2 "-d$d" -S -o out.s "$f") >"$OUT/gcc.log" 2>&1 ||
	{ cat "$OUT/gcc.log" >&2; exit 1; }
if [ -n "$fn" ]; then
	found=0
	for dump in "$OUT/${f##*/}".*; do
		[ -f "$dump" ] && grep -qxF ";; Function $fn" "$dump" || continue
		found=1
		echo "==== ${dump##*.}"
		awk -v header=";; Function $fn" '/^;; Function / { if (on) exit; on = ($0 == header) }
			on && /^;; |^Register [0-9]+ used|^Basic block|Spilling| now in |^Loop from |^Insn [0-9]+: |^Biv |giv at |[Gg]iv reg / { print; if (++n == 120) exit }' "$dump"
	done
	[ "$found" = 1 ] || { echo "rtl: no dump for $fn in $OUT" >&2; exit 1; }
fi
echo "rtl: dumps in $OUT"

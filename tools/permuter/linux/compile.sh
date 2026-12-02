#!/bin/bash
# permuter compile script: compile.sh input.c -o output.o
# Builds the candidate with SNC under wibo in the mode its draft was made for (flags.txt next
# to this script): CPP -> extern "C" {} wrapper, .cpp file (full C++); -Xc=cp -> wrapper, .c file
# (older C++ dialect); otherwise plain C. Each call works in its own small folder:
# wibo rescans the working folder on every file lookup, so a crowded /tmp makes it ~500x slower.
D=$(cd "$(dirname "$0")" && pwd); P=${CCC_PERM:-$HOME/ccc-perm}
IN=$(realpath "$1"); OUT=$(realpath -m "$3")
W=$(mktemp -d -p "$P/t"); FL=$(cat "$D/flags.txt"); X=c
case " $FL " in *" CPP "*) X=cpp; FL=${FL//CPP/};; esac
if [ $X = cpp ] || [[ "$FL" == *-Xc=cp* ]]; then { echo 'extern "C" {'; cat "$IN"; echo; echo '}'; } > "$W/c.$X"; else cp "$IN" "$W/c.$X"; fi
( cd "$W" && TMPDIR="$W" "$CCC_WIBO" "$CCC_SNC/pspsnc.exe" $FL -c c.$X -o c.o >/dev/null 2>&1 ) && mv "$W/c.o" "$OUT"
R=$?; rm -rf "$W"; exit $R

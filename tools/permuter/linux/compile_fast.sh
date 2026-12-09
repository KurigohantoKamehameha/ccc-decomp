#!/bin/bash
D=${0%/*}
IN=$1
OUT=$3
[[ $OUT == /* ]] || OUT=$PWD/$OUT
read -r FL < "$D/flags.txt"
W=${CCC_SHM:-/dev/shm}/ccp.$PPID
[[ -d $W ]] || mkdir -p "$W"
X=c
if [[ " $FL " == *" CPP "* ]]; then X=cpp; FL=${FL//CPP/}; fi
IFS= read -r -d '' SRC < "$IN"
if [[ $X == cpp || $FL == *-Xc=cp* ]]; then
  printf 'extern "C" {\n%s\n}\n' "$SRC" > "$W/c.$X"
else
  printf '%s' "$SRC" > "$W/c.$X"
fi
cd "$W" || exit 1
TMPDIR=$W exec "$CCC_WIBO" "$CCC_SNC/pspsnc.exe" $FL -c "c.$X" -o "$OUT" >/dev/null 2>&1

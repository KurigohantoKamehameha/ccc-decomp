#!/bin/bash
T=$HOME/mnt/CCC/tools
IN="$1"; OUT="$3"
TMP=$(mktemp --suffix=.c)
{ printf 'extern "C" {\n'; cat "$IN"; printf '\n}\n'; } > "$TMP"
$HOME/w/wibo $T/snc/pspsnc.exe -O2 -Xc=cp -c "$TMP" -o "$OUT" >/dev/null 2>&1
R=$?; rm -f "$TMP"; exit $R

#!/bin/bash
# decomp-permuter compile script for game code: plain C from the permuter -> extern "C" C++ with SNC.
# Needs WIBO, SNC_DIR and a TMPDIR outside a crowded /tmp (see docs/NOTES.md, session 28).
# SNC_FLAGS (default "-O2 -Xc=cp"); a .cpp file with plain -O2 is full C++ (bool etc.).
IN="$1"; OUT="$3"
W="${OUT%.o}.cpp"
{ echo 'extern "C" {'; cat "$IN"; echo '}'; } > "$W"
"$WIBO" "$SNC_DIR/pspsnc.exe" ${SNC_FLAGS:--O2 -Xc=cp} -c "$W" -o "$OUT" >/dev/null 2>&1

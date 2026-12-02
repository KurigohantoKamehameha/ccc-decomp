#!/bin/bash
IN="$1"; OUT="$3"
W="${OUT%.o}.cpp"
{ echo 'extern "C" {'; cat "$IN"; echo '}'; } > "$W"
"$WIBO" "$SNC_DIR/pspsnc.exe" ${SNC_FLAGS:--O2 -Xc=cp} -c "$W" -o "$OUT" >/dev/null 2>&1

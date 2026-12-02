#!/bin/bash
HERE=$(cd "$(dirname "$0")" && pwd)
src=$1; shift; n=$(basename $src .c); [ $# -gt 0 ] && n=${n}_$(echo "$*" | grep -o 'DEFINE_[A-Z]*' | sed 's/DEFINE_//')
mkdir -p $OUT/i $OUT/o
gcc -E -P -undef -nostdinc -D__mips__ -D__MIPSEL__ -I$HERE/stub -I$NL/libc/include -I$NL/libm/common "$@" $src -o $OUT/i/$n.c || exit 1
cd $OUT/i && TMPDIR=${TMPDIR:-$OUT} ${WIBO:-wibo} ${SNC_DIR:-.}/pspsnc.exe ${SNCFL:--O2} -c $OUT/i/$n.c -o $OUT/o/$n.o > $OUT/i/$n.snc 2>&1 || echo "snc fail $n"

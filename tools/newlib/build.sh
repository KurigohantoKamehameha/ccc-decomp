#!/bin/bash
# Preprocess one newlib 1.9.0 source with the host cpp and compile it with SNC (wibo).
# usage: NL=<newlib-1_9_0>/newlib OUT=<dir> build.sh path/to/file.c [extra cpp flags]
#   get the sources: git fetch --depth 1 origin tag newlib-1_9_0 (github.com/mirror/newlib-cygwin)
#   malloc: build.sh libc/stdlib/mallocr.c -DINTERNAL_NEWLIB -DMALLOC_ALIGNMENT=16 -DDEFINE_MALLOC
# Keep SNC, its temp dir and OUT outside a crowded /tmp: wibo's case-insensitive path lookup
# rescans directories, which made every compile take ~20 s instead of ~30 ms.
HERE=$(cd "$(dirname "$0")" && pwd)
src=$1; shift; n=$(basename $src .c); [ $# -gt 0 ] && n=${n}_$(echo "$*" | grep -o 'DEFINE_[A-Z]*' | sed 's/DEFINE_//')
mkdir -p $OUT/i $OUT/o
gcc -E -P -undef -nostdinc -D__mips__ -D__MIPSEL__ -I$HERE/stub -I$NL/libc/include -I$NL/libm/common "$@" $src -o $OUT/i/$n.c || exit 1
cd $OUT/i && TMPDIR=${TMPDIR:-$OUT} ${WIBO:-wibo} ${SNC_DIR:-.}/pspsnc.exe ${SNCFL:--O2} -c $OUT/i/$n.c -o $OUT/o/$n.o > $OUT/i/$n.snc 2>&1 || echo "snc fail $n"

#!/bin/sh
set -e
W=${1:-$HOME/g33}; HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$W"; cd "$W"
[ -d gcc ] || { git init -q gcc; cd gcc; git remote add origin https://github.com/gcc-mirror/gcc.git
  git fetch -q --depth 1 origin refs/tags/releases/gcc-3.3.3:refs/tags/gcc-3.3.3; git checkout -q gcc-3.3.3
  git apply "$HERE/gcc33-psp.patch"; cd gcc; flex -t gengtype-lex.l > gengtype-lex.c; cd "$W"; }
mkdir -p build; cd build
CC="gcc -std=gnu89 -fcommon -w -fno-strict-aliasing" ../gcc/configure --target=mipsel-elf --enable-languages=c \
  --disable-nls --without-headers --with-newlib --disable-shared --disable-threads > configure.log
make all-libiberty > libiberty.log
cd gcc && make cc1 CC="gcc -std=gnu89 -fcommon -w -fno-strict-aliasing" > cc1.log
echo "built $W/build/gcc/cc1"

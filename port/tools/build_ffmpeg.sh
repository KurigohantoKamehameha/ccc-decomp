#!/bin/sh
# build_ffmpeg.sh SOURCE PRESET OUTPUT: builds the few FFmpeg decoders the port needs (sound and movies) as static libraries.
# SOURCE is a checkout of FFmpeg 7.1 (https://github.com/FFmpeg/FFmpeg, tag n7.1), PRESET linux-x86 or windows-x86.
# The compiler flags are those of port/cmake/, because they change the layout of structures.
set -e
source=$(cd "$1" && pwd)
mkdir -p "$3"
output=$(cd "$3" && pwd)
flags="-msse2 -mfpmath=sse -malign-double"
case $2 in
linux-x86) set -- --cc="gcc -m32" --arch=x86 --target-os=linux --enable-cross-compile --extra-cflags="$flags -fno-pic" ;;
windows-x86) set -- --cross-prefix=i686-w64-mingw32- --arch=x86 --target-os=mingw32 --extra-cflags="$flags -mno-ms-bitfields" ;;
*) echo "unknown preset $2" && exit 1 ;;
esac
mkdir -p "$output/work"
cd "$output/work"
"$source/configure" "$@" --prefix="$output" --disable-everything --disable-autodetect --disable-programs --disable-doc \
    --disable-network --disable-avdevice --disable-avformat --disable-avfilter --disable-swscale --disable-swresample \
    --disable-postproc --disable-pthreads --disable-w32threads --disable-x86asm --disable-inline-asm --disable-debug \
    --enable-static --disable-shared --enable-decoder=atrac3,atrac3p,h264 --enable-small
make -j"$(nproc)"
make install
mkdir -p "$output/licenses"
cp "$source/COPYING.LGPLv2.1" "$output/licenses/FFmpeg.txt"

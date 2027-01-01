#!/bin/sh
# build_ffmpeg.sh SOURCE PRESET OUTPUT: builds the few FFmpeg decoders the port needs (sound and movies) as static libraries.
# SOURCE is a checkout of FFmpeg 7.1 (https://github.com/FFmpeg/FFmpeg, tag n7.1), PRESET linux-x86, windows-x86, linux-x64, linux-x64-high,
# linux-ppc, linux-arm64, macos-arm64 (on a Mac) or windows-x64.
# The compiler flags are those of port/cmake/, because they change the layout of structures.
set -e
source=$(cd "$1" && pwd)
mkdir -p "$3"
output=$(cd "$3" && pwd)
flags="-msse2 -mfpmath=sse -malign-double"
case $2 in
linux-x86) set -- --cc="gcc -m32" --arch=x86 --target-os=linux --enable-cross-compile --extra-cflags="$flags -fno-pic" ;;
windows-x86) set -- --cross-prefix=i686-w64-mingw32- --arch=x86 --target-os=mingw32 --extra-cflags="$flags -mno-ms-bitfields" ;;
linux-x64) set -- --arch=x86_64 --target-os=linux --extra-cflags="-fno-pic" --extra-ldflags="-no-pie" ;;
linux-x64-high) set -- --arch=x86_64 --target-os=linux --enable-pic ;;
linux-ppc) set -- --cross-prefix=powerpc-linux-gnu- --enable-cross-compile --arch=ppc --target-os=linux --disable-altivec \
    --extra-cflags="-ffp-contract=off" ;;
linux-arm64) set -- --cc="clang --target=aarch64-linux-gnu" --enable-cross-compile --arch=aarch64 --target-os=linux --enable-pic ;;
macos-arm64) set -- --cc=clang --arch=arm64 --target-os=darwin --enable-pic --extra-cflags="-arch arm64 -mmacosx-version-min=11.0" \
    --extra-ldflags="-arch arm64 -mmacosx-version-min=11.0" ;;
windows-x64) set -- --cross-prefix=x86_64-w64-mingw32- --arch=x86_64 --target-os=mingw32 --extra-cflags="-mno-ms-bitfields" ;;
*) echo "unknown preset $2" && exit 1 ;;
esac
mkdir -p "$output/work"
cd "$output/work"
"$source/configure" "$@" --prefix="$output" --disable-everything --disable-autodetect --disable-programs --disable-doc \
    --disable-network --disable-avdevice --disable-avformat --disable-avfilter --disable-swscale --disable-swresample \
    --disable-postproc --disable-pthreads --disable-w32threads --disable-x86asm --disable-inline-asm --disable-debug \
    --enable-static --disable-shared --enable-decoder=atrac3,atrac3p,h264 --enable-small
make -j"$(getconf _NPROCESSORS_ONLN)"
make install
mkdir -p "$output/licenses"
cp "$source/COPYING.LGPLv2.1" "$output/licenses/FFmpeg.txt"

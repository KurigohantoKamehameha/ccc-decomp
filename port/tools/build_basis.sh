#!/bin/sh
# build_basis.sh SOURCE PRESET OUTPUT: builds the decoder for the pictures of texture packs (KTX2) as a static library.
# SOURCE is a checkout of Basis Universal (https://github.com/BinomialLLC/basis_universal, Apache License 2.0); only its folders
# transcoder and zstd are used. PRESET is linux-x86, windows-x86, linux-x64, macos-arm64 or windows-x64. The compiler flags are those of port/cmake/.
set -e
source=$(cd "$1" && pwd)
mkdir -p "$3/lib" "$3/include"
output=$(cd "$3" && pwd)
x86="-msse2 -mfpmath=sse -malign-double"
flags="-O2 -fno-strict-aliasing -ffunction-sections -fdata-sections -w"
case $2 in
linux-x86) tools="" && flags="$flags $x86 -m32 -fno-pic" ;;
windows-x86) tools=i686-w64-mingw32- && flags="$flags $x86 -mno-ms-bitfields" ;;
linux-x64) tools="" && flags="$flags -fno-pic" ;;
linux-x64-high) tools="" && flags="$flags -fPIE" ;;
macos-arm64) tools="" && flags="$flags -arch arm64 -mmacosx-version-min=11.0" ;;
windows-x64) tools=x86_64-w64-mingw32- && flags="$flags -mno-ms-bitfields" ;;
*) echo "unknown preset $2" && exit 1 ;;
esac
# The port only asks for plain colours, so everything that makes another compressed format stays out.
for name in ASTC ASTC_HDR_4X4_RT_ENC ATC BC7 BC7_MODE5 DXT1 DXT5A ETC2_EAC_A8 ETC2_EAC_RG11 FULL_ETC2_ENCODER FXT1 HDR_IMAGE_INPUT \
    IMAGE_DECODER_WUFFS IMAGE_INPUT NEON PVRTC1 PVRTC2 SSE UASTC_HDR XUASTC; do
    flags="$flags -DBASISD_SUPPORT_$name=0"
done
cd "$output"
${tools}g++ $flags -std=c++17 -fno-exceptions -fno-rtti -c "$source/transcoder/basisu_transcoder.cpp" -o transcoder.o
${tools}gcc $flags -c "$source/zstd/zstddeclib.c" -o zstd.o
rm -f lib/libbasis.a
${tools}ar rcs lib/libbasis.a transcoder.o zstd.o
rm transcoder.o zstd.o
cp "$source"/transcoder/*.h "$source"/transcoder/*.inl include/
mkdir -p licenses
cp "$source/LICENSE" "licenses/Basis Universal.txt"

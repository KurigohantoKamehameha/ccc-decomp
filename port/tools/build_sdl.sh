#!/bin/sh
# build_sdl.sh SOURCE PRESET OUTPUT: builds SDL3 for Linux as a static library. Windows uses the finished one of the SDL project.
# SOURCE is the unpacked source of SDL 3.4 (https://github.com/libsdl-org/SDL, zlib license), PRESET linux-x86 or linux-x64.
# It finds the libraries of the desktop when the program starts, so the program runs where some of them are missing. Their headers are
# needed here, on Debian and Ubuntu as packages, with :i386 for linux-x86: libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev
# libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libegl-dev libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev
# libudev-dev, and libwayland-bin. SYSROOT can name another folder that contains them.
set -e
source=$(cd "$1" && pwd)
mkdir -p "$3"
output=$(cd "$3" && pwd)
case $2 in
linux-x86) triplet=i386-linux-gnu processor=i686 link=-m32 flags="-m32 -msse2 -mfpmath=sse" ;;
linux-x64) triplet=x86_64-linux-gnu processor=x86_64 link=-m64 flags=-m64 ;;
*) echo "unknown preset $2" && exit 1 ;;
esac
export PKG_CONFIG_LIBDIR="$SYSROOT/usr/lib/$triplet/pkgconfig:$SYSROOT/usr/share/pkgconfig"
export PKG_CONFIG_SYSROOT_DIR="$SYSROOT"
flags="$flags -ffunction-sections -fdata-sections"
if [ -n "$SYSROOT" ]; then
    flags="$flags -isystem $SYSROOT/usr/include -isystem $SYSROOT/usr/include/$triplet"
    link="$link -L$SYSROOT/usr/lib/$triplet -Wl,-rpath-link,$SYSROOT/usr/lib/$triplet"
fi
cmake -G Ninja -S "$source" -B "$output/work" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$output" \
    -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=$processor -DCMAKE_C_COMPILER=gcc -DCMAKE_C_FLAGS="$flags" -DCMAKE_EXE_LINKER_FLAGS="$link" \
    -DCMAKE_LIBRARY_ARCHITECTURE=$triplet -DCMAKE_PREFIX_PATH="$SYSROOT/usr" \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_DEPS_SHARED=ON -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF \
    -DSDL_CAMERA=OFF -DSDL_KMSDRM=OFF -DSDL_JACK=OFF -DSDL_SNDIO=OFF -DSDL_OSS=OFF -DSDL_OPENVR=OFF -DSDL_X11_XTEST=OFF -DSDL_LIBTHAI=OFF -DSDL_FRIBIDI=OFF
cmake --build "$output/work"
cmake --install "$output/work"
mkdir -p "$output/licenses"
cp "$source/LICENSE.txt" "$output/licenses/SDL.txt"

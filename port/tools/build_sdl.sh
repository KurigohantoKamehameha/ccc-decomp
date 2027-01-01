#!/bin/sh
# build_sdl.sh SOURCE PRESET OUTPUT: builds SDL3 as a static library, so that the program is a single file.
# SOURCE is the unpacked source of SDL 3.4 (https://github.com/libsdl-org/SDL, zlib license), PRESET windows-x86, windows-x64, linux-x86, linux-x64 or
# macos-arm64, which needs a Mac.
# On Linux it finds the libraries of the desktop when the program starts, so the program runs where some of them are missing. Their headers are
# needed here, on Debian and Ubuntu as packages, with :i386 for linux-x86: libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev
# libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libegl-dev libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev
# libudev-dev, and libwayland-bin. SYSROOT can name another folder that contains them.
set -e
source=$(cd "$1" && pwd)
mkdir -p "$3"
output=$(cd "$3" && pwd)
common="-DCMAKE_BUILD_TYPE=Release -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_CAMERA=OFF
    -DSDL_OPENVR=OFF"
sections="-ffunction-sections -fdata-sections"

build_windows() {
    # Not with the files of cmake/: their flags are for the game, and SDL has to fit together with the structures of Windows.
    cmake -G Ninja -S "$source" -B "$output/work" -DCMAKE_INSTALL_PREFIX="$output" -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=$1 \
        -DCMAKE_C_COMPILER=$1-w64-mingw32-gcc -DCMAKE_CXX_COMPILER=$1-w64-mingw32-g++ -DCMAKE_RC_COMPILER=$1-w64-mingw32-windres \
        -DCMAKE_C_FLAGS="$sections $2" -DCMAKE_CXX_FLAGS="$sections $2" $common
}

build_linux() {
    triplet=$1
    flags="$3 $sections"
    link=$4
    export PKG_CONFIG_LIBDIR="$SYSROOT/usr/lib/$triplet/pkgconfig:$SYSROOT/usr/share/pkgconfig"
    export PKG_CONFIG_SYSROOT_DIR="$SYSROOT"
    if [ -n "$SYSROOT" ]; then
        flags="$flags -isystem $SYSROOT/usr/include -isystem $SYSROOT/usr/include/$triplet"
        link="$link -L$SYSROOT/usr/lib/$triplet -Wl,-rpath-link,$SYSROOT/usr/lib/$triplet"
    fi
    cmake -G Ninja -S "$source" -B "$output/work" -DCMAKE_INSTALL_PREFIX="$output" -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=$2 \
        -DCMAKE_C_COMPILER=gcc -DCMAKE_C_FLAGS="$flags" -DCMAKE_EXE_LINKER_FLAGS="$link" -DCMAKE_LIBRARY_ARCHITECTURE=$triplet \
        -DCMAKE_PREFIX_PATH="$SYSROOT/usr" $common -DSDL_DEPS_SHARED=ON -DSDL_KMSDRM=OFF -DSDL_JACK=OFF -DSDL_SNDIO=OFF -DSDL_OSS=OFF \
        -DSDL_X11_XTEST=OFF -DSDL_LIBTHAI=OFF -DSDL_FRIBIDI=OFF
}

build_macos() {
    cmake -G Ninja -S "$source" -B "$output/work" -DCMAKE_INSTALL_PREFIX="$output" -DCMAKE_OSX_ARCHITECTURES=arm64 \
        -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 $common -DSDL_X11=OFF -DSDL_VULKAN=OFF -DSDL_RENDER_VULKAN=OFF
}

case $2 in
windows-x86) build_windows i686 -msse2 ;;
windows-x64) build_windows x86_64 ;;
linux-x86) build_linux i386-linux-gnu i686 "-m32 -msse2 -mfpmath=sse" -m32 ;;
macos-arm64) build_macos ;;
linux-x64) build_linux x86_64-linux-gnu x86_64 -m64 -m64 ;;
*) echo "unknown preset $2" && exit 1 ;;
esac
cmake --build "$output/work"
cmake --install "$output/work"
mkdir -p "$output/licenses"
cp "$source/LICENSE.txt" "$output/licenses/SDL.txt"

# 32-bit Windows with MinGW-w64, on Windows or from Linux. Debian and Ubuntu: apt install g++-mingw-w64-i686
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR i686)
set(CMAKE_C_COMPILER i686-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER i686-w64-mingw32-g++)
set(CMAKE_RC_COMPILER i686-w64-mingw32-windres)
# -mno-ms-bitfields keeps the PSP's struct layout.
foreach(language C CXX)
    set(CMAKE_${language}_FLAGS_INIT "-msse2 -mfpmath=sse -malign-double -mno-ms-bitfields")
endforeach()
set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -Wl,--disable-dynamicbase")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

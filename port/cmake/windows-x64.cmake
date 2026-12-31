# 64-bit Windows with MinGW-w64, on Windows or from Linux. Debian and Ubuntu: apt install g++-mingw-w64-x86-64
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)
# -mno-ms-bitfields keeps the PSP's struct layout.
foreach(language C CXX)
    set(CMAKE_${language}_FLAGS_INIT "-mno-ms-bitfields")
endforeach()
# The game keeps addresses in 4 bytes, so the program starts low; tools/low_addresses.py does the same for its stacks and memory.
set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -Wl,--disable-dynamicbase,--disable-high-entropy-va,--image-base,0x00400000")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

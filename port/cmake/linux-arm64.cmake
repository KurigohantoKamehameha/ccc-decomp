# 64-bit ARM with Clang, and everything above 4 GB: the processor, the compiler and the addresses of a Mac, for tests in an emulator.
# Debian and Ubuntu: apt install clang g++-aarch64-linux-gnu qemu-user
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_C_COMPILER_TARGET aarch64-linux-gnu)
set(CMAKE_CXX_COMPILER_TARGET aarch64-linux-gnu)
set(CCC_ADDRESS_START 0x100000000)
set(CCC_PROGRAM_PLACE 0x03400000)
set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -Wl,-Ttext-segment=0x103400000 -Wl,-Tdata=0x105000000 -Wl,--section-start=.VIDEO=0x104000000 -Wl,--section-start=.GAME=0x10B000000 -Wl,--section-start=.LOW=0x110000000")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

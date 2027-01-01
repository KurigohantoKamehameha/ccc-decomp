# 32-bit big-endian PowerPC, for testing the byte order. Debian and Ubuntu: apt install g++-powerpc-linux-gnu qemu-user
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR ppc)
set(CMAKE_C_COMPILER powerpc-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER powerpc-linux-gnu-g++)
set(CMAKE_AR powerpc-linux-gnu-ar CACHE FILEPATH "")
set(CMAKE_RANLIB powerpc-linux-gnu-ranlib CACHE FILEPATH "")
# A multiplication and an addition in one step round differently from the PC's, and then pictures cannot be compared.
set(CMAKE_C_FLAGS_INIT "-ffp-contract=off -Wno-psabi")
set(CMAKE_CXX_FLAGS_INIT "-ffp-contract=off -Wno-psabi")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -no-pie -Wl,-Ttext-segment=0x05000000 -Wl,--section-start=.game=0x0B000000")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

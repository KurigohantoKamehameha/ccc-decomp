# 64-bit Linux
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)
foreach(language C CXX)
    set(CMAKE_${language}_FLAGS_INIT "-m64")
endforeach()
set(CMAKE_ASM_FLAGS_INIT "-m64")
# Below the memory of the game, which starts at 0x08800000 and which a large program would reach from the usual place
set(CMAKE_EXE_LINKER_FLAGS_INIT "-no-pie -Wl,-Ttext-segment=0x05000000 -Wl,--section-start=.game=0x0B000000")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

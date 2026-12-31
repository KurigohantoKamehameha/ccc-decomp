# 32-bit Linux with Clang, the compiler of Macs, phones and newer consoles. Debian and Ubuntu: apt install clang gcc-multilib g++-multilib
include(${CMAKE_CURRENT_LIST_DIR}/linux-x86.cmake)
set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
# compat.h changes some instructions through the assembler, which has to read them as text for that.
foreach(language C CXX)
    string(APPEND CMAKE_${language}_FLAGS_INIT " -fno-integrated-as")
endforeach()

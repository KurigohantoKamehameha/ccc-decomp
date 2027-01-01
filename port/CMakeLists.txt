cmake_minimum_required(VERSION 3.20)
project(fate_extra_ccc_port C CXX ASM)

get_filename_component(CCC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CCC_PLATFORM null CACHE STRING "Folder in port/platform to build with")
option(CCC_LINK "Link the program (off: only compile, which needs no 32-bit system libraries)" ON)
option(CCC_SANITIZE "Build the port's own code with the address and undefined behaviour sanitizers" OFF)
option(CCC_SANITIZE_GAME "With CCC_SANITIZE: look for memory errors in the game's code too" OFF)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

if(CCC_PLATFORM STREQUAL null AND CMAKE_SIZEOF_VOID_P GREATER 4)
    # The test programs stop where an address of 64 bits is about to be kept in 4 bytes.
    add_compile_definitions(CCC_CHECK_ADDRESSES)
endif()

# Where the 4 GB start that the game's addresses count in (psp/address.h). A toolchain file sets it.
set(FIXED_PLACE -fno-pic)
if(CCC_ADDRESS_START)
    add_compile_definitions(CCC_ADDRESS_START=${CCC_ADDRESS_START})
    set(FIXED_PLACE -fPIE)
endif()
# Where the program brings all of its memory along: its own place in the game's addresses. The linker puts the parts at the places of
# platform/common/memory.c.
if(CCC_PROGRAM_PLACE)
    add_compile_definitions(CCC_PROGRAM_PLACE=${CCC_PROGRAM_PLACE})
endif()

set(GEN ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GEN})

# The game's own code, plus the graphics, file and sound libraries it came with. The C library is the platform's.
set(GAME_FOLDERS actor battle chara dungeon effect event field gfx layout math menu model script sound system)
set(GAME_SOURCES)
foreach(folder ${GAME_FOLDERS} gu cri libs)
    file(GLOB found CONFIGURE_DEPENDS ${CCC_ROOT}/src/${folder}/*.c ${CCC_ROOT}/src/${folder}/*.cpp)
    list(APPEND GAME_SOURCES ${found})
endforeach()
list(FILTER GAME_SOURCES EXCLUDE REGEX "/(guSetMatrix_internal|sceGuBoneMatrix)\\.c$")

# The C++ runtime of the original compiler: arrays with its own header, which other game code reads.
file(GLOB RUNTIME_SOURCES CONFIGURE_DEPENDS ${CCC_ROOT}/src/libc/__vec_*.cpp ${CCC_ROOT}/src/libc/__0FR*.c ${CCC_ROOT}/src/libc/__0FU*.c
    ${CCC_ROOT}/src/libc/__0FKfree*.c ${CCC_ROOT}/src/libc/EhStack_*.cpp ${CCC_ROOT}/src/libc/func_0898[48]*.cpp
    ${CCC_ROOT}/src/libc/__record_needed_destruction.c)
list(FILTER RUNTIME_SOURCES EXCLUDE REGEX "/func_(08988028|08988230)\\.cpp$")
list(APPEND GAME_SOURCES ${RUNTIME_SOURCES} ${CCC_ROOT}/src/libc/func_08987B04.c ${CCC_ROOT}/src/libc/func_08987D10.c
    ${CCC_ROOT}/src/libc/func_08987BA8.c)

# The names of unnamed data come from the sources that use them.
set(NAMING_SOURCES ${GAME_SOURCES})

# Code written for the PSP's vector unit is translated.
file(GLOB VFPU_SOURCES CONFIGURE_DEPENDS ${CCC_ROOT}/src/vfpu/*.c ${CCC_ROOT}/src/vfpu/*.cpp)
list(FILTER VFPU_SOURCES EXCLUDE REGEX "/(Crt_.*|__.*|sceVfpuMem.*|Vfpu_Vec2(Add|Sub|Scale))\\.c$")
foreach(source ${VFPU_SOURCES})
    get_filename_component(name ${source} NAME)
    add_custom_command(OUTPUT ${GEN}/${name}
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_vfpu.py ${source} ${GEN}/${name}
        DEPENDS ${source} tools/gen_vfpu.py VERBATIM)
    list(APPEND GAME_SOURCES ${GEN}/${name})
endforeach()

set(DATA_FLAGS)
if(APPLE OR (WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4))
    set(DATA_FLAGS --underscore)
elseif(NOT WIN32)
    set(DATA_FLAGS --elf)
endif()
add_custom_command(OUTPUT ${GEN}/data.s ${GEN}/pointed_functions.c
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_data.py ${GEN}/data.s ${GEN}/pointed_functions.c ${DATA_FLAGS}
    DEPENDS tools/pointed_functions.txt ${CCC_ROOT}/symbols/symbol_addrs.txt ${CCC_ROOT}/symbols/matches.tsv tools/gen_data.py
            ${NAMING_SOURCES} VERBATIM)

# On 64-bit systems pointers in the game's memory are a small class (compat/ref64.h), so its C files are compiled as C++ there.
set(GAME_CXX_STANDARD 98)
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(GAME_CXX_STANDARD 17)
    set(ALL_SOURCES ${GAME_SOURCES})
    set(GAME_SOURCES)
    foreach(source ${ALL_SOURCES})
        if(source MATCHES "\\.c$")
            get_filename_component(name ${source} NAME_WE)
            file(CONFIGURE OUTPUT ${GEN}/c/${name}.cpp CONTENT "#define PORT_C_FILE\nextern \"C\" {\n#include \"${source}\"\n}\n" @ONLY)
            set_property(SOURCE ${GEN}/c/${name}.cpp APPEND PROPERTY OBJECT_DEPENDS ${source})
            list(APPEND GAME_SOURCES ${GEN}/c/${name}.cpp)
        else()
            list(APPEND GAME_SOURCES ${source})
        endif()
    endforeach()
endif()

# C functions may end without a value; as C++ the compiler would leave out everything that leads there.
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(C_AS_CXX -fno-strict-return)
else()
    set(C_AS_CXX -fsanitize=unreachable -fsanitize-trap=unreachable)
endif()

add_library(ccc_game OBJECT ${GAME_SOURCES} ${GEN}/data.s ${GEN}/pointed_functions.c compat/english.cpp compat/game_text.cpp compat/gu_matrix.c compat/label_text.cpp compat/libc.c compat/menu_pointer.cpp compat/mod_files.cpp
    compat/name_typing.cpp compat/pc_settings.cpp compat/backlog_voice.cpp compat/button_names.cpp compat/fast_forward.cpp compat/free_camera.cpp compat/gamepad_light.cpp compat/photo_mode.cpp compat/quick_save.cpp compat/reading.cpp compat/subtitles.cpp compat/text_lines.cpp compat/vector.cpp compat/vibration.cpp
    compat/wide.cpp)
target_include_directories(ccc_game PRIVATE ${CCC_ROOT}/include compat)
file(GLOB OWN_SOURCES compat/*.cpp)
set_source_files_properties(${OWN_SOURCES} PROPERTIES COMPILE_DEFINITIONS PORT_OWN_CODE)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Their headers are those of the system, which need the real language.
    set_source_files_properties(${OWN_SOURCES} PROPERTIES COMPILE_OPTIONS -fno-ms-compatibility)
endif()
set_target_properties(ccc_game PROPERTIES C_STANDARD 11 CXX_STANDARD ${GAME_CXX_STANDARD} CXX_EXTENSIONS ON C_EXTENSIONS ON
    POSITION_INDEPENDENT_CODE OFF)
target_compile_options(ccc_game PRIVATE
    $<$<COMPILE_LANGUAGE:C,CXX>:-include ${CMAKE_CURRENT_SOURCE_DIR}/compat/compat.h>
    # The original compilers accepted all of this. Overlapping views of one object and padding are part of the code.
    $<$<COMPILE_LANGUAGE:C,CXX>:-fpermissive -w -fno-strict-aliasing -fwrapv ${FIXED_PLACE} -ffp-contract=off>
    $<$<COMPILE_LANG_AND_ID:C,GNU>:-fno-aggressive-loop-optimizations>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-fno-aggressive-loop-optimizations>
    $<$<COMPILE_LANGUAGE:C,CXX>:-fno-delete-null-pointer-checks -fno-builtin -fsigned-char -fno-stack-protector>
    # Calculating with four numbers at once needs aligned addresses, which the game does not always have (compat.h).
    $<$<COMPILE_LANGUAGE:C,CXX>:-fno-tree-vectorize -fno-tree-slp-vectorize>
    # Variables a C file defines without a value share their storage with the game data.
    $<$<COMPILE_LANGUAGE:C>:-fcommon>
    # `new` may return null in this game, and the code after it expects that.
    $<$<COMPILE_LANGUAGE:CXX>:-fcheck-new>
    $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<NOT:$<EQUAL:${CMAKE_SIZEOF_VOID_P},4>>>:${C_AS_CXX}>
    # Files have private classes and inline helpers with the same name. Without this the linker would keep only one of them.
    # Clang has no such option: compat.h makes helpers private, and tests/names.py looks for classes.
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-fno-weak>
    # What Clang calls an error and the original compilers accepted. The Microsoft mode allows functions as `void *`.
    $<$<COMPILE_LANG_AND_ID:C,Clang,AppleClang>:-Wno-int-conversion -Wno-implicit-function-declaration -Wno-return-mismatch -Wno-return-type -Wno-parentheses>
    $<$<COMPILE_LANG_AND_ID:CXX,Clang,AppleClang>:-fms-compatibility -fgnuc-version=4.2.1 -Wno-return-mismatch -Wno-address-of-temporary -Wno-parentheses>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions -fno-rtti -fno-threadsafe-statics>)

# Compares the sizes of the game's structures and the places of their members with the PSP's (cmake --build ... -t layout).
add_library(layout OBJECT EXCLUDE_FROM_ALL tests/struct_layout.cpp)
target_include_directories(layout PRIVATE ${CCC_ROOT}/include)
target_compile_options(layout PRIVATE -DCCC_PORT -std=gnu++11 -w -fsigned-char)

# The PSP's system calls. Whatever port/psp does not define yet gets a stand-in that logs its name.
file(GLOB PSP_SOURCES CONFIGURE_DEPENDS psp/*.c dialog/*.c)
file(GLOB MODDING_SOURCES CONFIGURE_DEPENDS modding/*.c)
add_custom_command(OUTPUT ${GEN}/missing_calls.c
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_missing.py ${GEN}/missing_calls.c ${PSP_SOURCES}
    DEPENDS ${PSP_SOURCES} psp/imports.txt tools/gen_missing.py VERBATIM)
add_library(ccc_missing OBJECT ${GEN}/missing_calls.c)
target_include_directories(ccc_missing PRIVATE psp)

add_custom_target(report
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/report.py --nm ${CMAKE_NM}
            $<TARGET_OBJECTS:ccc_game> $<TARGET_OBJECTS:ccc_missing>
    COMMAND_EXPAND_LISTS VERBATIM DEPENDS ccc_game ccc_missing)

set(BASIS_DIR "$ENV{BASIS_DIR}" CACHE PATH "Folder with the decoder built by tools/build_basis.sh")
set(FFMPEG_DIR "$ENV{FFMPEG_DIR}" CACHE PATH "Folder with the FFmpeg built by tools/build_ffmpeg.sh")
if(CCC_LINK)
    if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/platform/${CCC_PLATFORM}/CMakeLists.txt)
        message(FATAL_ERROR "There is no platform '${CCC_PLATFORM}' in port/platform")
    endif()
    add_library(ccc_psp OBJECT ${PSP_SOURCES} codec/aes.c codec/deflate.c codec/inflate.c codec/png.c codec/vcdiff.c ${MODDING_SOURCES})
    target_include_directories(ccc_psp PRIVATE ${CCC_ROOT}/include)
    target_compile_options(ccc_psp PRIVATE ${FIXED_PLACE} $<$<NOT:$<CONFIG:Debug>>:-O3>)
    # Music, voices and movies need a small FFmpeg (tools/build_ffmpeg.sh). Without it the game runs, but leaves them out.
    find_library(AVCODEC_LIBRARY avcodec PATHS ${FFMPEG_DIR}/lib NO_DEFAULT_PATH)
    find_library(AVUTIL_LIBRARY avutil PATHS ${FFMPEG_DIR}/lib NO_DEFAULT_PATH)
    if(AVCODEC_LIBRARY AND AVUTIL_LIBRARY)
        target_sources(ccc_psp PRIVATE codec/codec_ffmpeg.c)
        target_include_directories(ccc_psp PRIVATE ${FFMPEG_DIR}/include)
        set(CODEC_LIBRARIES ${AVCODEC_LIBRARY} ${AVUTIL_LIBRARY} m)
        if(WIN32)
            list(APPEND CODEC_LIBRARIES bcrypt)
        endif()
    else()
        message(STATUS "No FFmpeg in FFMPEG_DIR: no music, voices and movies")
        target_sources(ccc_psp PRIVATE codec/codec_none.c)
    endif()
    # Texture packs need a decoder for their pictures (tools/build_basis.sh). Without it the game only has its own textures.
    find_library(BASIS_LIBRARY basis PATHS ${BASIS_DIR}/lib NO_DEFAULT_PATH)
    if(BASIS_LIBRARY)
        target_sources(ccc_psp PRIVATE codec/picture_basis.cpp)
        set_source_files_properties(codec/picture_basis.cpp PROPERTIES COMPILE_OPTIONS "-std=c++17;-w;-fno-exceptions;-fno-rtti"
            INCLUDE_DIRECTORIES ${BASIS_DIR}/include)
        # Tables of the C++ library with these numbers do not fit together with -malign-double.
        if(CMAKE_CXX_COMPILER_ID MATCHES Clang AND CMAKE_SIZEOF_VOID_P EQUAL 4)
            set_property(SOURCE codec/picture_basis.cpp APPEND PROPERTY COMPILE_OPTIONS -mlong-double-64)
        endif()
        list(APPEND CODEC_LIBRARIES ${BASIS_LIBRARY})
    else()
        message(STATUS "No decoder in BASIS_DIR: no texture packs")
        target_sources(ccc_psp PRIVATE codec/picture_none.c)
    endif()
    # Finds mistakes that happen to do no harm here. Only for the port's own code: the game's breaks these rules on purpose.
    if(CCC_SANITIZE)
        target_compile_options(ccc_psp PRIVATE -fsanitize=address,undefined -fsanitize-recover=address -fno-omit-frame-pointer -O1)
        add_link_options(-fsanitize=address,undefined)
        if(CCC_SANITIZE_GAME)
            target_compile_options(ccc_game PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:-fsanitize=address -fsanitize-recover=address -fno-omit-frame-pointer>)
        endif()
    endif()
    add_library(ccc_platform OBJECT)
    add_subdirectory(platform/${CCC_PLATFORM})
    set(PROGRAM_SOURCES language.c settings.c install/archive.c install/disc.c install/install.c install/english_patch.c install/game_cipher.c install/json.c install/translation.c setup/painter.c setup/setup.c setup/texts.c $<TARGET_OBJECTS:ccc_game> $<TARGET_OBJECTS:ccc_missing> $<TARGET_OBJECTS:ccc_psp>)
    add_executable(ccc main.c ${PROGRAM_SOURCES})
    # Tries a system without the game's data (cmake --build ... -t platform_test).
    add_executable(platform_test EXCLUDE_FROM_ALL tests/platform_test.c ${PROGRAM_SOURCES})
    foreach(program ccc platform_test)
        target_link_libraries(${program} PRIVATE ccc_platform ${CODEC_LIBRARIES})
        set_target_properties(${program} PROPERTIES LINKER_LANGUAGE CXX)
    endforeach()
    if(WIN32 AND TARGET SDL3::SDL3-shared)
        add_custom_command(TARGET ccc POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3-shared> $<TARGET_FILE_DIR:ccc> VERBATIM)
    endif()
endif()

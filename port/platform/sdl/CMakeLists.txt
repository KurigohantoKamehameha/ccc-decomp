# Global, because the main file copies the library next to the program.
set(CMAKE_FIND_PACKAGE_TARGETS_GLOBAL ON)
find_package(SDL3 REQUIRED CONFIG)
target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/platform_sdl.c ${CMAKE_CURRENT_SOURCE_DIR}/system_sdl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/input_method.c ${CMAKE_CURRENT_SOURCE_DIR}/window.c ${CMAKE_CURRENT_SOURCE_DIR}/web.c ${CMAKE_CURRENT_SOURCE_DIR}/sound_device.c ${CMAKE_CURRENT_SOURCE_DIR}/input.c
    ${CMAKE_CURRENT_SOURCE_DIR}/gamepad_extras.c ${CMAKE_CURRENT_SOURCE_DIR}/haptics.c ${CMAKE_CURRENT_SOURCE_DIR}/shortcut.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/haptic_mix.c
    ${CMAKE_CURRENT_SOURCE_DIR}/graphics_sdl.c ${CMAKE_CURRENT_SOURCE_DIR}/movie.c ${CMAKE_CURRENT_SOURCE_DIR}/graphics_gpu.c ${CMAKE_CURRENT_SOURCE_DIR}/graphics_gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/memory.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/crash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/low_threads.c)
target_link_libraries(ccc_platform PUBLIC SDL3::SDL3)
set(ICON_TOOL ${CMAKE_CURRENT_SOURCE_DIR}/../../tools/make_icon.py)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ICON_TOOL})
execute_process(COMMAND ${Python3_EXECUTABLE} ${ICON_TOOL} ${GEN} COMMAND_ERROR_IS_FATAL ANY)
target_include_directories(ccc_platform PRIVATE ${GEN})
if(WIN32)
    # The icon of the program file
    enable_language(RC)
    target_sources(ccc_platform PRIVATE ${GEN}/icon.rc)
    target_link_libraries(ccc_platform PUBLIC imm32 ole32 uuid winhttp)
    # The finished SDL of its project has no folder like this, so a program that is made with it has to be packed with the texts beside it.
    set(SDL_ROOT ${SDL3_DIR})
    while(NOT EXISTS ${SDL_ROOT}/licenses AND NOT SDL_ROOT STREQUAL "/" AND NOT SDL_ROOT MATCHES "^.:/?$" AND SDL_ROOT)
        cmake_path(GET SDL_ROOT PARENT_PATH SDL_ROOT)
    endwhile()
    if(EXISTS ${SDL_ROOT}/licenses AND EXISTS ${FFMPEG_DIR}/licenses AND EXISTS ${BASIS_DIR}/licenses)
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            set(IS_64 1)
        else()
            set(IS_64 0)
        endif()
        set(FILES_TOOL ${CMAKE_CURRENT_SOURCE_DIR}/../../tools/player_files.py)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${FILES_TOOL} ${CMAKE_CURRENT_SOURCE_DIR}/../../version.h)
        execute_process(COMMAND ${Python3_EXECUTABLE} ${FILES_TOOL} ${GEN} --is-64 ${IS_64} --libraries ${SDL_ROOT} ${FFMPEG_DIR} ${BASIS_DIR}
            COMMAND_ERROR_IS_FATAL ANY)
        target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/player_files.c)
        target_compile_definitions(ccc_platform PRIVATE CCC_PLAYER_FILES)
    else()
        message(STATUS "The licences of SDL, FFmpeg or Basis are missing: the program does not carry them")
    endif()
    # Without this Windows opens a terminal beside the game.
    target_link_options(ccc_platform PUBLIC -mwindows)
elseif(APPLE)
    target_link_libraries(ccc_platform PUBLIC "-framework CoreFoundation")
    # The places of platform/common/memory.c, 4 GB further. The program itself begins where the forbidden part ends. The system wants the parts
    # in the order of their places, so the large empty variables go behind the video memory. Apple's newer linker gets this wrong in Xcode 16.
    target_link_options(ccc_platform PUBLIC -Wl,-ld_classic -Wl,-pagezero_size,0x103400000 -Wl,-segaddr,__VIDEO,0x104000000
        -Wl,-rename_section,__DATA,__bss,__BSS,__bss -Wl,-rename_section,__DATA,__common,__BSS,__common -Wl,-segaddr,__BSS,0x105000000
        -Wl,-segaddr,__GAME,0x10B000000 -Wl,-segaddr,__LOW,0x110000000)
else()
    # So that it also starts on systems with older ones.
    target_link_options(ccc_platform PUBLIC -static-libgcc -static-libstdc++)
    target_link_libraries(ccc_platform PUBLIC ${CMAKE_DL_LIBS})
endif()

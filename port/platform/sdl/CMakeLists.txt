# Global, because the main file copies the library next to the program.
set(CMAKE_FIND_PACKAGE_TARGETS_GLOBAL ON)
find_package(SDL3 REQUIRED CONFIG)
target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/platform_sdl.c ${CMAKE_CURRENT_SOURCE_DIR}/system_sdl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/input_method.c ${CMAKE_CURRENT_SOURCE_DIR}/window.c ${CMAKE_CURRENT_SOURCE_DIR}/sound_device.c ${CMAKE_CURRENT_SOURCE_DIR}/input.c
    ${CMAKE_CURRENT_SOURCE_DIR}/gamepad_extras.c ${CMAKE_CURRENT_SOURCE_DIR}/haptics.c ${CMAKE_CURRENT_SOURCE_DIR}/shortcut.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/haptic_mix.c
    ${CMAKE_CURRENT_SOURCE_DIR}/graphics_sdl.c ${CMAKE_CURRENT_SOURCE_DIR}/movie.c ${CMAKE_CURRENT_SOURCE_DIR}/graphics_gpu.c ${CMAKE_CURRENT_SOURCE_DIR}/graphics_gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/memory.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/crash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/low_threads.c)
target_link_libraries(ccc_platform PUBLIC SDL3::SDL3)
if(WIN32)
    target_link_libraries(ccc_platform PUBLIC imm32 ole32 uuid)
else()
    # So that it also starts on systems with older ones.
    target_link_options(ccc_platform PUBLIC -static-libgcc -static-libstdc++)
endif()

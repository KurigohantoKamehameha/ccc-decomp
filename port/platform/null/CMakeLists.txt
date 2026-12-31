if(WIN32)
    # Windows has no POSIX threads or folders, so its test build takes those from SDL, as the real one does.
    # The graphics card can be tested there too, without a window.
    set(CMAKE_FIND_PACKAGE_TARGETS_GLOBAL ON)
    find_package(SDL3 REQUIRED CONFIG)
    set(NULL_SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../sdl/system_sdl.c ${CMAKE_CURRENT_SOURCE_DIR}/../sdl/graphics_sdl.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../sdl/graphics_gpu.c ${CMAKE_CURRENT_SOURCE_DIR}/../sdl/movie.c ${CMAKE_CURRENT_SOURCE_DIR}/../sdl/graphics_gl.c)
    target_link_libraries(ccc_platform PUBLIC SDL3::SDL3)
else()
    set(NULL_SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../common/posix.c)
endif()
target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/platform_null.c ${CMAKE_CURRENT_SOURCE_DIR}/checker.c ${NULL_SYSTEM}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/memory.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/crash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/low_threads.c)
# It uses the game's headers, so it is compiled like the game.
target_sources(ccc_game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/jump.cpp)
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/jump.cpp TARGET_DIRECTORY ccc_game PROPERTIES COMPILE_DEFINITIONS PORT_OWN_CODE)

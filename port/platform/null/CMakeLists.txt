target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/platform_null.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/posix.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/memory.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/crash.c)

# Windows still needs its own version of common/posix.c.
target_sources(ccc_platform PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/platform_null.c ${CMAKE_CURRENT_SOURCE_DIR}/../common/posix.c)

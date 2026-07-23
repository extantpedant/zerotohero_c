cmake_minimum_required(VERSION 4.3.4)

project(ZeroToHeroC)

#creates the cmake_files.json
set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
set(CMAKE_C_FLAGS "-std=c23 -Wall -O2")

add_executable(test src/main.c)

add_library(kvStore)
target_sources(kvStore
    PRIVATE
        src/kv.c
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            inc
        FILES
            inc/kv.h
)

target_link_libraries(test
    PRIVATE
        kvStore
)

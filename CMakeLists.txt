cmake_minimum_required(VERSION 4.3.4)

project(ZeroToHeroC)

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

#add_executable(play hello.c)
add_library(kv src/kv.c)
target_include_directories(kv PRIVATE inc)
#target_link_libraries(db, kv)

cmake_minimum_required(VERSION 3.10)
project(ToApply C)

set(CMAKE_C_STANDARD 11)

add_executable(ToApply main.c)
target_link_libraries(ToApply m)
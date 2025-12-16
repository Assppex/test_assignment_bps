cmake_minimum_required(VERSION 3.8)

project(hexbin_convertion VERSION 0.0.1 C)
set(CMAKE_C_STANDARD 23)

add_executable(hexbin_conv hexbin_convert.c)
target_include_directories(hexbin_conv PUBLIC includes/public)

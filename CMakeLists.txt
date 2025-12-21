cmake_minimum_required(VERSION 3.8)

project(hexbin_conversion VERSION 0.0.1 LANGUAGES C)
set(CMAKE_C_STANDARD 17)


set(SRC src/convert_to_bin.c src/convert_to_hex.c src/utils.c) 
set(INC includes/public)

add_executable(hexbin_conv src/hexbin_convert.c ${SRC})

target_compile_definitions(hexbin_conv PRIVATE 
    $<$<CONFIG:Debug>:DEBUG>
)

option(ENABLE_TESTS "Enable tests" OFF)

if(ENABLE_TESTS)
    add_library(hexbin_conv_lib ${SRC})
    target_include_directories(hexbin_conv_lib PUBLIC ${INC})
    enable_testing()

    add_subdirectory(submodules/googletest)
    add_subdirectory(tests)
endif()

target_include_directories(hexbin_conv PUBLIC ${INC})


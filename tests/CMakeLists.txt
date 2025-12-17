cmake_minimum_required(VERSION 3.0)

project("tests")

enable_testing()
add_executable(test_app main.cpp)


target_link_libraries(test_app gtest_main gmock_main hexbin_conv_lib)

add_test(NAME hexbin_conv_test COMMAND test_app)



configure_file(
    test1.hex
    ${CMAKE_BINARY_DIR}/tests/test1.hex
    COPYONLY
)
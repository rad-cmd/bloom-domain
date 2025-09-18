cmake_minimum_required(VERSION 3.16)
project(bloom_domain C)
set(CMAKE_C_STANDARD 11)

add_library(bloom src/bloom.c)
target_include_directories(bloom PUBLIC include)

add_executable(bloom_demo src/main.c)
target_link_libraries(bloom_demo PRIVATE bloom)

enable_testing()
add_executable(test_bloom tests/test_bloom.c)
target_link_libraries(test_bloom PRIVATE bloom)
add_test(NAME bloom_basic COMMAND test_bloom)
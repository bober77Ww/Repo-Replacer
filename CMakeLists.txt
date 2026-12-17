cmake_minimum_required(VERSION 3.16)
project(sec4_replace LANGUAGES CXX)

add_executable(sec4_replace
    programma/main.cpp
    programma/read.cpp
    programma/replacer.cpp
)

target_compile_features(sec4_replace PRIVATE cxx_std_17)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY "https://github.com/google/googletest.git"
    GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(googletest)


add_executable(sec4_replace_tests
    tests/test_read.cpp
    tests/test_replacer.cpp
    programma/read.cpp
    programma/replacer.cpp
)

target_compile_features(sec4_replace_tests PRIVATE cxx_std_17)
target_include_directories(sec4_replace_tests PRIVATE programma)
target_link_libraries(sec4_replace_tests PRIVATE GTest::gtest_main)
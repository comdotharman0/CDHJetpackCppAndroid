cmake_minimum_required(VERSION 3.20)
project(math_core LANGUAGES CXX)

add_library(math_core STATIC
    src/dispatcher.cpp
)

target_include_directories(math_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(math_core PUBLIC cxx_std_20)

option(MATH_CORE_BUILD_TESTS "Build the standalone math_core tests" ON)

if(MATH_CORE_BUILD_TESTS)
    enable_testing()

    add_executable(math_core_tests
        tests/test_main.cpp
    )
    target_link_libraries(math_core_tests PRIVATE math_core)
    target_compile_features(math_core_tests PRIVATE cxx_std_20)

    add_test(NAME math_core_tests COMMAND math_core_tests)
endif()

cmake_minimum_required(VERSION 3.22.1)
project(native_lib LANGUAGES CXX)

set(MATH_CORE_BUILD_TESTS OFF CACHE BOOL "Disable standalone core tests" FORCE)
add_subdirectory(
    "${CMAKE_CURRENT_LIST_DIR}/../../../../../core"
    "${CMAKE_CURRENT_BINARY_DIR}/math_core"
)
set_target_properties(math_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(native-lib SHARED native-lib.cpp)
target_compile_features(native-lib PRIVATE cxx_std_20)
target_link_libraries(native-lib PRIVATE math_core log)

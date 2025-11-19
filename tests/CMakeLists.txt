# Tests CMakeLists.txt
cmake_minimum_required(VERSION 3.14)
project(MST_Tests VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Enable testing
enable_testing()

# Include FetchContent for downloading dependencies
include(FetchContent)

# Fetch Google Test
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Create interface library for the MST headers
add_library(mst_lib INTERFACE)
target_include_directories(mst_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

add_executable(tests
    test_mst_node.cpp
    test_mst_edge.cpp
    test_union_find.cpp
    test_kruskal.cpp
)

target_link_libraries(tests
    PRIVATE
    mst_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)

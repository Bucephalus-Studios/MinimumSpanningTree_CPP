cmake_minimum_required(VERSION 3.16)
project(MinimumSpanningTree LANGUAGES CXX)

add_library(MinimumSpanningTree INTERFACE)
add_library(MinimumSpanningTree::MinimumSpanningTree ALIAS MinimumSpanningTree)

target_include_directories(MinimumSpanningTree INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(MinimumSpanningTree INTERFACE cxx_std_17)

option(MINIMUMSPANNINGTREE_BUILD_TESTS "Build tests" OFF)
option(MINIMUMSPANNINGTREE_BUILD_BENCHMARKS "Build benchmarks" OFF)

if(MINIMUMSPANNINGTREE_BUILD_TESTS OR MINIMUMSPANNINGTREE_BUILD_BENCHMARKS)
    include(FetchContent)
endif()

if(MINIMUMSPANNINGTREE_BUILD_TESTS)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    add_subdirectory(tests)
endif()

if(MINIMUMSPANNINGTREE_BUILD_BENCHMARKS)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.8.3
    )
    FetchContent_MakeAvailable(benchmark)
    add_subdirectory(benchmarks)
endif()

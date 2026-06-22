cmake_minimum_required(VERSION 3.16)
project(MinimumSpanningTree LANGUAGES CXX)

add_library(MinimumSpanningTree INTERFACE)
add_library(MinimumSpanningTree::MinimumSpanningTree ALIAS MinimumSpanningTree)

target_include_directories(MinimumSpanningTree INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(MinimumSpanningTree INTERFACE cxx_std_17)

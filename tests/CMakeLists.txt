# Tests CMakeLists.txt

add_executable(mst_tests
    test_mst_node.cpp
    test_mst_edge.cpp
    test_union_find.cpp
    test_kruskal.cpp
)

target_link_libraries(mst_tests
    PRIVATE
    mst_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(mst_tests)

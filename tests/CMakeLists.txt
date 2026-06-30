add_executable(tests
    test_mst_edge.cpp
    test_mst_node.cpp
    test_kruskal.cpp
    test_union_find.cpp
)

target_link_libraries(tests
    PRIVATE
        MinimumSpanningTree
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)

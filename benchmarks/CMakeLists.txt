add_executable(benchmarks
    benchmark_kruskal.cpp
)

target_link_libraries(benchmarks
    PRIVATE
        MinimumSpanningTree
        benchmark::benchmark
)

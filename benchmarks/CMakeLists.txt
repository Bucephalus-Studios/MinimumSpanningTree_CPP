# Benchmarks CMakeLists.txt

add_executable(mst_benchmarks
    benchmark_kruskal.cpp
)

target_link_libraries(mst_benchmarks
    PRIVATE
    mst_lib
    benchmark::benchmark
)

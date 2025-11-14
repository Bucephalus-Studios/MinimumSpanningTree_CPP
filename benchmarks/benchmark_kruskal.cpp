#include <benchmark/benchmark.h>
#include "MinimumSpanningTree.hpp"
#include <vector>
#include <random>

using namespace MinimumSpanningTree;

/**
 * Helper function to generate random nodes for benchmarking
 */
std::vector<MST_Node<double>> generateRandomNodes(size_t count, int seed = 42)
{
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(0.0, 1000.0);

    std::vector<MST_Node<double>> nodes;
    nodes.reserve(count);

    for (size_t i = 0; i < count; ++i)
    {
        nodes.emplace_back("Node" + std::to_string(i), dist(rng), dist(rng));
    }

    return nodes;
}

/**
 * Helper function to generate grid-based nodes
 */
std::vector<MST_Node<double>> generateGridNodes(size_t gridSize)
{
    std::vector<MST_Node<double>> nodes;
    nodes.reserve(gridSize * gridSize);

    for (size_t i = 0; i < gridSize; ++i)
    {
        for (size_t j = 0; j < gridSize; ++j)
        {
            nodes.emplace_back("Node_" + std::to_string(i) + "_" + std::to_string(j),
                             static_cast<double>(i),
                             static_cast<double>(j));
        }
    }

    return nodes;
}

// Benchmark Kruskal's algorithm with small node sets
static void BM_Kruskal_Small_10(benchmark::State& state)
{
    auto nodes = generateRandomNodes(10);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(10);
}
BENCHMARK(BM_Kruskal_Small_10);

static void BM_Kruskal_Small_20(benchmark::State& state)
{
    auto nodes = generateRandomNodes(20);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(20);
}
BENCHMARK(BM_Kruskal_Small_20);

// Benchmark Kruskal's algorithm with medium node sets
static void BM_Kruskal_Medium_50(benchmark::State& state)
{
    auto nodes = generateRandomNodes(50);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(50);
}
BENCHMARK(BM_Kruskal_Medium_50);

static void BM_Kruskal_Medium_100(benchmark::State& state)
{
    auto nodes = generateRandomNodes(100);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(100);
}
BENCHMARK(BM_Kruskal_Medium_100);

// Benchmark Kruskal's algorithm with larger node sets
static void BM_Kruskal_Large_200(benchmark::State& state)
{
    auto nodes = generateRandomNodes(200);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(200);
}
BENCHMARK(BM_Kruskal_Large_200);

static void BM_Kruskal_Large_500(benchmark::State& state)
{
    auto nodes = generateRandomNodes(500);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(500);
}
BENCHMARK(BM_Kruskal_Large_500);

// Benchmark with varying node counts for complexity analysis
static void BM_Kruskal_Scalability(benchmark::State& state)
{
    auto nodes = generateRandomNodes(state.range(0));
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_Kruskal_Scalability)
    ->RangeMultiplier(2)
    ->Range(8, 256)
    ->Complexity(benchmark::oNLogN);

// Benchmark grid configurations (dense graphs)
static void BM_Kruskal_Grid_5x5(benchmark::State& state)
{
    auto nodes = generateGridNodes(5);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(25);
}
BENCHMARK(BM_Kruskal_Grid_5x5);

static void BM_Kruskal_Grid_10x10(benchmark::State& state)
{
    auto nodes = generateGridNodes(10);
    for (auto _ : state)
    {
        auto mst = generateMST_Kruskal(nodes);
        benchmark::DoNotOptimize(mst);
    }
    state.SetComplexityN(100);
}
BENCHMARK(BM_Kruskal_Grid_10x10);

// Benchmark distance calculation
static void BM_DistanceCalculation(benchmark::State& state)
{
    std::tuple<double, double> pos1 = std::make_tuple(10.5, 20.3);
    std::tuple<double, double> pos2 = std::make_tuple(30.7, 40.1);

    for (auto _ : state)
    {
        double dist = calculateDistance(pos1, pos2);
        benchmark::DoNotOptimize(dist);
    }
}
BENCHMARK(BM_DistanceCalculation);

// Benchmark edge generation and sorting
static void BM_EdgeGeneration(benchmark::State& state)
{
    auto nodes = generateRandomNodes(state.range(0));
    for (auto _ : state)
    {
        auto edges = generateSortedEdges(nodes);
        benchmark::DoNotOptimize(edges);
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_EdgeGeneration)
    ->RangeMultiplier(2)
    ->Range(8, 128)
    ->Complexity(benchmark::oN);

// Benchmark UnionFind operations
static void BM_UnionFind_Operations(benchmark::State& state)
{
    const int n = state.range(0);

    for (auto _ : state)
    {
        UnionFind uf;

        // Make sets
        for (int i = 0; i < n; ++i)
        {
            uf.makeSet(std::to_string(i));
        }

        // Perform unions
        for (int i = 0; i < n - 1; ++i)
        {
            uf.unite(std::to_string(i), std::to_string(i + 1));
        }

        // Perform finds
        for (int i = 0; i < n; ++i)
        {
            auto root = uf.find(std::to_string(i));
            benchmark::DoNotOptimize(root);
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_UnionFind_Operations)
    ->RangeMultiplier(2)
    ->Range(8, 512)
    ->Complexity(benchmark::oN);

BENCHMARK_MAIN();

#include <gtest/gtest.h>
#include "MinimumSpanningTree.hpp"
#include <vector>
#include <set>
#include <cmath>

using namespace MinimumSpanningTree;

/**
 * Test suite for Kruskal's MST algorithm
 */
class KruskalTest : public ::testing::Test
{
protected:
    void SetUp() override {}
    void TearDown() override {}

    // Helper to check if MST has correct number of edges
    bool hasCorrectEdgeCount(const std::vector<std::pair<std::string, std::string>>& mst, size_t nodeCount)
    {
        return mst.size() == (nodeCount > 0 ? nodeCount - 1 : 0);
    }

    // Helper to verify all nodes are connected
    bool isConnected(const std::vector<std::pair<std::string, std::string>>& connections,
                    const std::vector<std::string>& nodeIds)
    {
        if (nodeIds.size() < 2)
            return true;

        std::set<std::string> visited;
        std::vector<std::pair<std::string, std::string>> edges = connections;

        visited.insert(nodeIds[0]);
        bool changed = true;

        while (changed)
        {
            changed = false;
            for (const auto& edge : edges)
            {
                if (visited.count(edge.first) && !visited.count(edge.second))
                {
                    visited.insert(edge.second);
                    changed = true;
                }
                else if (visited.count(edge.second) && !visited.count(edge.first))
                {
                    visited.insert(edge.first);
                    changed = true;
                }
            }
        }

        return visited.size() == nodeIds.size();
    }
};

TEST_F(KruskalTest, EmptyNodeVector)
{
    std::vector<MST_Node<int>> nodes;
    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(mst.empty());
}

TEST_F(KruskalTest, SingleNode)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", 0, 0);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(mst.empty());
}

TEST_F(KruskalTest, TwoNodes)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", 0, 0);
    nodes.emplace_back("B", 3, 4);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_EQ(mst.size(), 1);
    EXPECT_TRUE((mst[0].first == "A" && mst[0].second == "B") ||
                (mst[0].first == "B" && mst[0].second == "A"));
}

TEST_F(KruskalTest, ThreeNodesTriangle)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", 0, 0);
    nodes.emplace_back("B", 3, 0);
    nodes.emplace_back("C", 0, 4);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));
    std::vector<std::string> nodeIds = {"A", "B", "C"};
    EXPECT_TRUE(isConnected(mst, nodeIds));
}

TEST_F(KruskalTest, FourNodesSquare)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", 0, 0);
    nodes.emplace_back("B", 1, 0);
    nodes.emplace_back("C", 1, 1);
    nodes.emplace_back("D", 0, 1);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));
    std::vector<std::string> nodeIds = {"A", "B", "C", "D"};
    EXPECT_TRUE(isConnected(mst, nodeIds));
}

TEST_F(KruskalTest, LinearConfiguration)
{
    std::vector<MST_Node<double>> nodes;
    nodes.emplace_back("A", 0.0, 0.0);
    nodes.emplace_back("B", 1.0, 0.0);
    nodes.emplace_back("C", 2.0, 0.0);
    nodes.emplace_back("D", 3.0, 0.0);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));
    std::vector<std::string> nodeIds = {"A", "B", "C", "D"};
    EXPECT_TRUE(isConnected(mst, nodeIds));
}

TEST_F(KruskalTest, StarConfiguration)
{
    std::vector<MST_Node<double>> nodes;
    nodes.emplace_back("Center", 0.0, 0.0);
    nodes.emplace_back("N", 0.0, 1.0);
    nodes.emplace_back("S", 0.0, -1.0);
    nodes.emplace_back("E", 1.0, 0.0);
    nodes.emplace_back("W", -1.0, 0.0);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));

    // In a star configuration, all edges should connect to center
    int centerConnections = 0;
    for (const auto& edge : mst)
    {
        if (edge.first == "Center" || edge.second == "Center")
        {
            centerConnections++;
        }
    }
    EXPECT_EQ(centerConnections, 4);
}

TEST_F(KruskalTest, IdenticalPositions)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", 0, 0);
    nodes.emplace_back("B", 0, 0);
    nodes.emplace_back("C", 0, 0);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));
}

TEST_F(KruskalTest, LargeNodeSet)
{
    std::vector<MST_Node<double>> nodes;
    const int nodeCount = 50;

    for (int i = 0; i < nodeCount; ++i)
    {
        nodes.emplace_back("Node" + std::to_string(i),
                          static_cast<double>(i),
                          static_cast<double>(i * i % 20));
    }

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));

    std::vector<std::string> nodeIds;
    for (int i = 0; i < nodeCount; ++i)
    {
        nodeIds.push_back("Node" + std::to_string(i));
    }
    EXPECT_TRUE(isConnected(mst, nodeIds));
}

TEST_F(KruskalTest, DistanceCalculationCorrectness)
{
    double dist = calculateDistance(std::make_tuple(0, 0), std::make_tuple(3, 4));
    EXPECT_DOUBLE_EQ(dist, 5.0);

    dist = calculateDistance(std::make_tuple(1, 1), std::make_tuple(4, 5));
    EXPECT_DOUBLE_EQ(dist, 5.0);

    dist = calculateDistance(std::make_tuple(0.0, 0.0), std::make_tuple(1.0, 1.0));
    EXPECT_DOUBLE_EQ(dist, std::sqrt(2.0));
}

TEST_F(KruskalTest, NegativeCoordinates)
{
    std::vector<MST_Node<int>> nodes;
    nodes.emplace_back("A", -5, -5);
    nodes.emplace_back("B", -2, -2);
    nodes.emplace_back("C", 3, 3);

    auto mst = generateMST_Kruskal(nodes);

    EXPECT_TRUE(hasCorrectEdgeCount(mst, nodes.size()));
    std::vector<std::string> nodeIds = {"A", "B", "C"};
    EXPECT_TRUE(isConnected(mst, nodeIds));
}

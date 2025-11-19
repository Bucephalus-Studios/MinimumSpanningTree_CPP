#include <gtest/gtest.h>
#include "classes/MST_Edge.hpp"

/**
 * Test suite for MST_Edge class
 */
class MST_EdgeTest : public ::testing::Test
{
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(MST_EdgeTest, ConstructorInitializesCorrectly)
{
    MST_Edge edge("A", "B", 5.5);

    EXPECT_EQ(edge.getNodeA(), "A");
    EXPECT_EQ(edge.getNodeB(), "B");
    EXPECT_DOUBLE_EQ(edge.getWeight(), 5.5);
}

TEST_F(MST_EdgeTest, ComparisonOperatorLessThan)
{
    MST_Edge edge1("A", "B", 3.0);
    MST_Edge edge2("C", "D", 5.0);

    EXPECT_TRUE(edge1 < edge2);
    EXPECT_FALSE(edge2 < edge1);
}

TEST_F(MST_EdgeTest, ComparisonOperatorEqual)
{
    MST_Edge edge1("A", "B", 4.0);
    MST_Edge edge2("C", "D", 4.0);

    EXPECT_FALSE(edge1 < edge2);
    EXPECT_FALSE(edge2 < edge1);
}

TEST_F(MST_EdgeTest, ZeroWeight)
{
    MST_Edge edge("X", "Y", 0.0);

    EXPECT_DOUBLE_EQ(edge.getWeight(), 0.0);
}

TEST_F(MST_EdgeTest, LargeWeight)
{
    MST_Edge edge("P", "Q", 1000000.5);

    EXPECT_DOUBLE_EQ(edge.getWeight(), 1000000.5);
}

TEST_F(MST_EdgeTest, SortingMultipleEdges)
{
    std::vector<MST_Edge> edges;
    edges.emplace_back("A", "B", 5.0);
    edges.emplace_back("C", "D", 2.0);
    edges.emplace_back("E", "F", 8.0);
    edges.emplace_back("G", "H", 1.0);

    std::sort(edges.begin(), edges.end());

    EXPECT_DOUBLE_EQ(edges[0].getWeight(), 1.0);
    EXPECT_DOUBLE_EQ(edges[1].getWeight(), 2.0);
    EXPECT_DOUBLE_EQ(edges[2].getWeight(), 5.0);
    EXPECT_DOUBLE_EQ(edges[3].getWeight(), 8.0);
}

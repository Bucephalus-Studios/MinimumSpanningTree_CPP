#include <gtest/gtest.h>
#include "MinimumSpanningTree.hpp"

using namespace MinimumSpanningTree;

/**
 * Test suite for UnionFind class
 */
class UnionFindTest : public ::testing::Test
{
protected:
    UnionFind uf;

    void SetUp() override
    {
        // Initialize a fresh UnionFind for each test
        uf = UnionFind();
    }

    void TearDown() override {}
};

TEST_F(UnionFindTest, MakeSetCreatesIndependentSets)
{
    uf.makeSet("A");
    uf.makeSet("B");
    uf.makeSet("C");

    EXPECT_EQ(uf.find("A"), "A");
    EXPECT_EQ(uf.find("B"), "B");
    EXPECT_EQ(uf.find("C"), "C");
}

TEST_F(UnionFindTest, UniteConnectsTwoElements)
{
    uf.makeSet("A");
    uf.makeSet("B");

    bool united = uf.unite("A", "B");

    EXPECT_TRUE(united);
    EXPECT_EQ(uf.find("A"), uf.find("B"));
}

TEST_F(UnionFindTest, UniteReturnsFalseForSameSet)
{
    uf.makeSet("A");
    uf.makeSet("B");

    uf.unite("A", "B");
    bool united_again = uf.unite("A", "B");

    EXPECT_FALSE(united_again);
}

TEST_F(UnionFindTest, PathCompressionWorks)
{
    uf.makeSet("A");
    uf.makeSet("B");
    uf.makeSet("C");
    uf.makeSet("D");

    uf.unite("A", "B");
    uf.unite("B", "C");
    uf.unite("C", "D");

    std::string root = uf.find("D");
    EXPECT_EQ(uf.find("A"), root);
    EXPECT_EQ(uf.find("B"), root);
    EXPECT_EQ(uf.find("C"), root);
}

TEST_F(UnionFindTest, UnionByRankOptimization)
{
    uf.makeSet("A");
    uf.makeSet("B");
    uf.makeSet("C");
    uf.makeSet("D");
    uf.makeSet("E");

    uf.unite("A", "B");
    uf.unite("C", "D");
    uf.unite("A", "C");
    uf.unite("E", "A");

    std::string root = uf.find("E");
    EXPECT_EQ(uf.find("A"), root);
    EXPECT_EQ(uf.find("B"), root);
    EXPECT_EQ(uf.find("C"), root);
    EXPECT_EQ(uf.find("D"), root);
}

TEST_F(UnionFindTest, MultipleDisjointSets)
{
    uf.makeSet("A");
    uf.makeSet("B");
    uf.makeSet("C");
    uf.makeSet("D");

    uf.unite("A", "B");
    uf.unite("C", "D");

    EXPECT_EQ(uf.find("A"), uf.find("B"));
    EXPECT_EQ(uf.find("C"), uf.find("D"));
    EXPECT_NE(uf.find("A"), uf.find("C"));
}

TEST_F(UnionFindTest, LargeSetUnions)
{
    const int numElements = 100;
    for (int i = 0; i < numElements; ++i)
    {
        uf.makeSet(std::to_string(i));
    }

    for (int i = 0; i < numElements - 1; ++i)
    {
        uf.unite(std::to_string(i), std::to_string(i + 1));
    }

    std::string root = uf.find("0");
    for (int i = 1; i < numElements; ++i)
    {
        EXPECT_EQ(uf.find(std::to_string(i)), root);
    }
}

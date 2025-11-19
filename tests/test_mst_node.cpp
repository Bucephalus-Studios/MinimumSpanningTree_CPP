#include <gtest/gtest.h>
#include "classes/MST_Node.hpp"
#include <tuple>

/**
 * Test suite for MST_Node class
 */
class MST_NodeTest : public ::testing::Test
{
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(MST_NodeTest, ConstructorWithTuple)
{
    std::tuple<int, int> position = std::make_tuple(10, 20);
    MST_Node<int> node("node1", position);

    EXPECT_EQ(node.getId(), "node1");
    EXPECT_EQ(node.getPosition(), position);
    EXPECT_EQ(node.getX(), 10);
    EXPECT_EQ(node.getY(), 20);
}

TEST_F(MST_NodeTest, ConstructorWithCoordinates)
{
    MST_Node<int> node("node2", 15, 25);

    EXPECT_EQ(node.getId(), "node2");
    EXPECT_EQ(node.getX(), 15);
    EXPECT_EQ(node.getY(), 25);
}

TEST_F(MST_NodeTest, DoubleCoordinates)
{
    MST_Node<double> node("node3", 3.14, 2.718);

    EXPECT_EQ(node.getId(), "node3");
    EXPECT_DOUBLE_EQ(node.getX(), 3.14);
    EXPECT_DOUBLE_EQ(node.getY(), 2.718);
}

TEST_F(MST_NodeTest, GettersReturnCorrectValues)
{
    MST_Node<float> node("test_node", 1.5f, 2.5f);

    EXPECT_EQ(node.getId(), "test_node");
    EXPECT_FLOAT_EQ(node.getX(), 1.5f);
    EXPECT_FLOAT_EQ(node.getY(), 2.5f);

    auto pos = node.getPosition();
    EXPECT_FLOAT_EQ(std::get<0>(pos), 1.5f);
    EXPECT_FLOAT_EQ(std::get<1>(pos), 2.5f);
}

TEST_F(MST_NodeTest, NegativeCoordinates)
{
    MST_Node<int> node("negative", -10, -20);

    EXPECT_EQ(node.getX(), -10);
    EXPECT_EQ(node.getY(), -20);
}

TEST_F(MST_NodeTest, ZeroCoordinates)
{
    MST_Node<int> node("origin", 0, 0);

    EXPECT_EQ(node.getX(), 0);
    EXPECT_EQ(node.getY(), 0);
}

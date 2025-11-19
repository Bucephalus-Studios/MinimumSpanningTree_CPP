#pragma once
#include <string>

/**
 * @brief Represents an edge in a graph for MST algorithms
 *
 * Encapsulates connection between two nodes with an associated weight (distance).
 * Provides comparison operators for sorting by weight in MST algorithms.
 */
class MST_Edge
{
private:
    std::string m_nodeA;
    std::string m_nodeB;
    double m_weight;

public:
    /**
     * @brief Construct an edge between two nodes
     * @param firstNode ID of the first node
     * @param secondNode ID of the second node
     * @param edgeWeight Weight/distance of the edge
     */
    MST_Edge(const std::string& firstNode, const std::string& secondNode, double edgeWeight)
        : m_nodeA(firstNode), m_nodeB(secondNode), m_weight(edgeWeight) {}

    /**
     * @brief Get the ID of the first node
     */
    const std::string& getNodeA() const { return m_nodeA; }

    /**
     * @brief Get the ID of the second node
     */
    const std::string& getNodeB() const { return m_nodeB; }

    /**
     * @brief Get the weight of the edge
     */
    double getWeight() const { return m_weight; }

    /**
     * @brief Comparison operator for sorting edges by weight
     */
    bool operator<(const MST_Edge& other) const
    {
        return m_weight < other.m_weight;
    }
};
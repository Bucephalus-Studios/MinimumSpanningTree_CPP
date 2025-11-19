#pragma once
#include "classes/MST_Edge.hpp"
#include "classes/MST_Node.hpp"
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <string>

/**
 * @brief A library for creating Minimum Spanning Trees using various algorithms
 */
namespace MinimumSpanningTree
{
    /**
     * @brief Union-Find (Disjoint Set Union) data structure
     *
     * Efficiently manages disjoint sets with path compression and union by rank.
     * Used in Kruskal's algorithm to detect cycles.
     */
    class UnionFind
    {
    private:
        std::unordered_map<std::string, std::string> m_parent;
        std::unordered_map<std::string, int> m_rank;

    public:
        /**
         * @brief Initialize a new element in the union-find structure
         * @param element The element to add
         */
        void makeSet(const std::string& element)
        {
            m_parent[element] = element;
            m_rank[element] = 0;
        }

        /**
         * @brief Find the root of an element with path compression
         * @param element The element to find
         * @return The root of the set containing the element
         */
        std::string find(const std::string& element)
        {
            if (m_parent[element] != element)
            {
                m_parent[element] = find(m_parent[element]);
            }
            return m_parent[element];
        }

        /**
         * @brief Unite two sets using union by rank
         * @param elementA First element
         * @param elementB Second element
         * @return true if sets were united, false if already in same set
         */
        bool unite(const std::string& elementA, const std::string& elementB)
        {
            std::string rootA = find(elementA);
            std::string rootB = find(elementB);

            if (rootA == rootB)
                return false;

            if (m_rank[rootA] < m_rank[rootB])
            {
                m_parent[rootA] = rootB;
            }
            else if (m_rank[rootA] > m_rank[rootB])
            {
                m_parent[rootB] = rootA;
            }
            else
            {
                m_parent[rootB] = rootA;
                m_rank[rootA]++;
            }

            return true;
        }
    };

    /**
     * @brief Calculate Euclidean distance between two positions
     * @tparam CoordType The coordinate type
     * @param pos1 First position
     * @param pos2 Second position
     * @return Euclidean distance between the positions
     */
    template<typename CoordType>
    double calculateDistance(const std::tuple<CoordType, CoordType>& pos1,
                           const std::tuple<CoordType, CoordType>& pos2)
    {
        CoordType deltaX = std::get<0>(pos2) - std::get<0>(pos1);
        CoordType deltaY = std::get<1>(pos2) - std::get<1>(pos1);
        return std::sqrt(static_cast<double>(deltaX * deltaX + deltaY * deltaY));
    }

    /**
     * @brief Generate all possible edges between nodes
     * @tparam CoordType The coordinate type used by nodes
     * @param nodes Vector of nodes
     * @return Vector of edges sorted by weight
     */
    template<typename CoordType>
    std::vector<MST_Edge> generateSortedEdges(const std::vector<MST_Node<CoordType>>& nodes)
    {
        std::vector<MST_Edge> edges;
        const size_t nodeCount = nodes.size();

        for (size_t i = 0; i < nodeCount; ++i)
        {
            for (size_t j = i + 1; j < nodeCount; ++j)
            {
                double distance = calculateDistance(nodes[i].getPosition(), nodes[j].getPosition());
                edges.emplace_back(nodes[i].getId(), nodes[j].getId(), distance);
            }
        }

        std::sort(edges.begin(), edges.end());
        return edges;
    }

    /**
     * @brief Initialize Union-Find structure with all nodes
     * @tparam CoordType The coordinate type used by nodes
     * @param nodes Vector of nodes
     * @param unionFind Union-Find structure to initialize
     */
    template<typename CoordType>
    void initializeUnionFind(const std::vector<MST_Node<CoordType>>& nodes, UnionFind& unionFind)
    {
        for (const auto& node : nodes)
        {
            unionFind.makeSet(node.getId());
        }
    }

    /**
     * @brief Build MST connections using sorted edges and union-find
     * @param edges Sorted edges to process
     * @param unionFind Union-Find structure for cycle detection
     * @param targetEdgeCount Number of edges needed for MST (nodes - 1)
     * @return Vector of node ID pairs representing MST connections
     */
    inline std::vector<std::pair<std::string, std::string>> buildMSTConnections(
        const std::vector<MST_Edge>& edges,
        UnionFind& unionFind,
        size_t targetEdgeCount)
    {
        std::vector<std::pair<std::string, std::string>> connections;
        connections.reserve(targetEdgeCount);

        for (const auto& edge : edges)
        {
            if (unionFind.unite(edge.getNodeA(), edge.getNodeB()))
            {
                connections.emplace_back(edge.getNodeA(), edge.getNodeB());

                if (connections.size() == targetEdgeCount)
                    break;
            }
        }

        return connections;
    }

    /**
     * @brief Generate minimum spanning tree using Kruskal's algorithm
     *
     * Implements Kruskal's algorithm with optimized Union-Find data structure.
     * Time complexity: O(E log E) where E is the number of edges.
     * Space complexity: O(V + E) where V is the number of vertices.
     *
     * @tparam CoordType The coordinate type used by nodes
     * @param nodes Vector of nodes to connect
     * @return Vector of pairs representing connections between node IDs
     */
    template<typename CoordType>
    std::vector<std::pair<std::string, std::string>> generateMST_Kruskal(
        const std::vector<MST_Node<CoordType>>& nodes)
    {
        if (nodes.size() < 2)
            return {};

        std::vector<MST_Edge> sortedEdges = generateSortedEdges(nodes);

        UnionFind unionFind;
        initializeUnionFind(nodes, unionFind);

        const size_t targetEdgeCount = nodes.size() - 1;
        return buildMSTConnections(sortedEdges, unionFind, targetEdgeCount);
    }
}
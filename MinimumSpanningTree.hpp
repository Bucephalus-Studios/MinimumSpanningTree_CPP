#pragma once
#include "MST_Edge.hpp"
#include "MST_Node.hpp"
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>

/**
 * @brief A library for creating Minimum Spanning Trees using various algorithms
 */
namespace MinimumSpanningTree
{
    /**
     * @brief Calculate Euclidean distance between two positions
     */
    template<typename CoordType>
    double calculateDistance(const std::tuple<CoordType, CoordType>& pos1, 
                           const std::tuple<CoordType, CoordType>& pos2)
    {
        CoordType dx = std::get<0>(pos2) - std::get<0>(pos1);
        CoordType dy = std::get<1>(pos2) - std::get<1>(pos1);
        return std::sqrt(static_cast<double>(dx * dx + dy * dy));
    }

    /**
     * @brief Find root of a node in Union-Find data structure with path compression
     */
    std::string findRoot(std::unordered_map<std::string, std::string>& parent, const std::string& node)
    {
        if (parent[node] != node) 
        {
            parent[node] = findRoot(parent, parent[node]); // Path compression
        }
        return parent[node];
    }

    /**
     * @brief Generate minimum spanning tree using Kruskal's algorithm
     * 
     * @param nodes Vector of nodes to connect
     * @return Vector of pairs representing connections between node IDs
     */
    template<typename CoordType>
    std::vector< std::pair<std::string, std::string> > generateMST_Kruskal( const std::vector< MST_Node<CoordType> >& nodes )
    {
        std::vector<MST_Edge> edges;
        std::vector< std::pair<std::string, std::string> > connections;
        
        if (nodes.size() < 2) 
        {
            return connections; // No connections needed for less than 2 nodes
        }
        
        // Generate all edges between node pairs
        for (size_t i = 0; i < nodes.size(); ++i) 
        {
            for (size_t j = i + 1; j < nodes.size(); ++j) 
            {
                double distance = calculateDistance(nodes[i].getPosition(), nodes[j].getPosition());
                edges.emplace_back(nodes[i].getId(), nodes[j].getId(), distance);
            }
        }
        
        // Sort edges by weight (distance)
        std::sort(edges.begin(), edges.end());
        
        // Initialize Union-Find data structure
        std::unordered_map<std::string, std::string> parent;
        for (const auto& node : nodes) 
        {
            parent[node.getId()] = node.getId(); // Each node is its own parent initially
        }
        
        // Kruskal's algorithm
        for (const MST_Edge& edge : edges) 
        {
            std::string rootA = findRoot(parent, edge.nodeA);
            std::string rootB = findRoot(parent, edge.nodeB);
            
            // If nodes are in different components, add edge to MST
            if (rootA != rootB) 
            {
                connections.push_back({edge.nodeA, edge.nodeB});
                parent[rootA] = rootB; // Union operation
                
                // Stop when we have n-1 edges (where n is number of nodes)
                if (connections.size() == nodes.size() - 1) 
                {
                    break;
                }
            }
        }
        
        return connections;
    }
}
#pragma once
#include <string>

/**
 * @brief Represents an edge in a graph for MST algorithms
 */
struct MST_Edge 
{
    std::string nodeA;
    std::string nodeB;
    double weight;
    
    MST_Edge(const std::string& a, const std::string& b, double w) 
        : nodeA(a), nodeB(b), weight(w) {}
    
    // Comparison operator for sorting edges by weight
    bool operator<(const MST_Edge& other) const 
    {
        return weight < other.weight;
    }
};
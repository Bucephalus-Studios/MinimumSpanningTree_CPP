#pragma once
#include <string>
#include <tuple>

/**
 * @brief Represents a node in a graph for MST algorithms
 * Template allows for different coordinate types (int, double, etc.)
 */
template<typename CoordType>
struct MST_Node 
{
    std::string id;
    std::tuple<CoordType, CoordType> position;
    
    MST_Node(const std::string& nodeId, const std::tuple<CoordType, CoordType>& pos) 
        : id(nodeId), position(pos) {}
    
    MST_Node(const std::string& nodeId, CoordType x, CoordType y) 
        : id(nodeId), position(std::make_tuple(x, y)) {}
    
    /**
     * @brief Get the position of this node
     */
    std::tuple<CoordType, CoordType> getPosition() const 
    {
        return position;
    }
    
    /**
     * @brief Get the ID of this node
     */
    std::string getId() const 
    {
        return id;
    }
};
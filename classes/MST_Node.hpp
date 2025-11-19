#pragma once
#include <string>
#include <tuple>

/**
 * @brief Represents a node in a graph for MST algorithms
 *
 * Template allows for different coordinate types (int, double, float, etc.)
 * Encapsulates node identity and 2D spatial position.
 *
 * @tparam CoordType The type used for coordinates (int, double, float, etc.)
 */
template<typename CoordType>
class MST_Node
{
private:
    std::string m_id;
    std::tuple<CoordType, CoordType> m_position;

public:
    /**
     * @brief Construct a node with ID and position tuple
     * @param nodeId Unique identifier for the node
     * @param nodePosition 2D position as a tuple (x, y)
     */
    MST_Node(const std::string& nodeId, const std::tuple<CoordType, CoordType>& nodePosition)
        : m_id(nodeId), m_position(nodePosition) {}

    /**
     * @brief Construct a node with ID and individual coordinates
     * @param nodeId Unique identifier for the node
     * @param xCoord X coordinate
     * @param yCoord Y coordinate
     */
    MST_Node(const std::string& nodeId, CoordType xCoord, CoordType yCoord)
        : m_id(nodeId), m_position(std::make_tuple(xCoord, yCoord)) {}

    /**
     * @brief Get the position of this node
     * @return 2D position as a tuple (x, y)
     */
    const std::tuple<CoordType, CoordType>& getPosition() const
    {
        return m_position;
    }

    /**
     * @brief Get the X coordinate
     * @return X coordinate value
     */
    CoordType getX() const
    {
        return std::get<0>(m_position);
    }

    /**
     * @brief Get the Y coordinate
     * @return Y coordinate value
     */
    CoordType getY() const
    {
        return std::get<1>(m_position);
    }

    /**
     * @brief Get the ID of this node
     * @return Node identifier
     */
    const std::string& getId() const
    {
        return m_id;
    }
};
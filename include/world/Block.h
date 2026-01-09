#pragma once

#include <cstdint>

namespace cppcraft {

class Block {
public:
    // Block type ID
    enum class Type : uint16_t {
        AIR = 0,
        GRASS,
        DIRT,
        STONE,
        WOOD,
        LEAVES,
        // Add more block types here
        MAX_TYPES
    };

    // Constructor
    Block(Type blockType = Type::AIR) : m_type(static_cast<uint16_t>(blockType)) {}

    // Get block type
    Type getType() const { return static_cast<Type>(m_type); }
    void setType(Type newType) { m_type = static_cast<uint16_t>(newType); }

    // Check if block is air
    bool isAir() const { return m_type == static_cast<uint16_t>(Type::AIR); }
    
    // Check if block is solid (for collision detection and rendering)
    bool isSolid() const {
        return m_type != static_cast<uint16_t>(Type::AIR);
    }

private:
    uint16_t m_type; // Block type ID
};

} // namespace cppcraft

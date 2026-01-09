#pragma once

#include <array>
#include <glm/glm.hpp>
#include <world/Block.h>

namespace cppcraft {

class Chunk {
public:
    // Chunk dimensions
    static constexpr int CHUNK_SIZE_X = 16;
    static constexpr int CHUNK_SIZE_Y = 256;
    static constexpr int CHUNK_SIZE_Z = 16;
    static constexpr int CHUNK_VOLUME = CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z;

    // Chunk position structure
    struct Position {
        int x, z;
        
        Position() : x(0), z(0) {}
        Position(int x, int z) : x(x), z(z) {}
        
        bool operator==(const Position& other) const {
            return x == other.x && z == other.z;
        }
        
        bool operator!=(const Position& other) const {
            return !(*this == other);
        }
    };

    // Constructor and destructor
    Chunk(const Position& pos);
    ~Chunk() = default;

    // Disable copy and move operations
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;
    Chunk(Chunk&&) = delete;
    Chunk& operator=(Chunk&&) = delete;

    // Get chunk position
    const Position& getPosition() const { return position; }

    // Block access methods
    Block& getBlock(int x, int y, int z);
    const Block& getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, Block::Type type);
    void setBlock(int x, int y, int z, const Block& block);

    // Check if coordinates are within chunk bounds
    bool isInBounds(int x, int y, int z) const;

    // Get world position
    glm::vec3 getWorldPosition() const;

    // Mark chunk as modified
    bool isModified() const { return modified; }
    void setModified(bool modified) { this->modified = modified; }

    // Reset chunk
    void reset();

private:
    // Convert 3D coordinates to 1D index
    int getIndex(int x, int y, int z) const;

    // Chunk position
    Position position;
    
    // Block data
    std::array<Block, CHUNK_VOLUME> blocks;
    
    // Whether the chunk has been modified
    bool modified;
};

} // namespace cppcraft
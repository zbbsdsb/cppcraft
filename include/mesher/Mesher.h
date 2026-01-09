#pragma once

#include <world/Chunk.h>
#include <mesher/Mesh.h>

namespace cppcraft {

class Mesher {
public:
    Mesher() = default;
    ~Mesher() = default;

    // Disable copy and move operations
    Mesher(const Mesher&) = delete;
    Mesher& operator=(const Mesher&) = delete;
    Mesher(Mesher&&) = delete;
    Mesher& operator=(Mesher&&) = delete;

    // Generate mesh for a chunk
    Mesh generateMesh(const Chunk& chunk);

private:
    // Vectors for 6 directions
    static constexpr glm::vec3 DIRECTIONS[6] = {
        {1.0f, 0.0f, 0.0f},   // Right
        {-1.0f, 0.0f, 0.0f},  // Left
        {0.0f, 1.0f, 0.0f},   // Up
        {0.0f, -1.0f, 0.0f},  // Down
        {0.0f, 0.0f, 1.0f},   // Front
        {0.0f, 0.0f, -1.0f}   // Back
    };

    // Normal vectors for 6 directions
    static constexpr glm::vec3 NORMALS[6] = {
        {1.0f, 0.0f, 0.0f},   // Right
        {-1.0f, 0.0f, 0.0f},  // Left
        {0.0f, 1.0f, 0.0f},   // Up
        {0.0f, -1.0f, 0.0f},  // Down
        {0.0f, 0.0f, 1.0f},   // Front
        {0.0f, 0.0f, -1.0f}   // Back
    };

    // Check if neighboring block is visible
    bool isNeighborVisible(const Chunk& chunk, int x, int y, int z, int dirIndex) const;
    
    // Generate vertices for a face
    void generateFace(Mesh& mesh, const Chunk& chunk, int x, int y, int z, int dirIndex) const;
};

} // namespace cppcraft
﻿#include <mesher/Mesher.h>
#include <world/Block.h>

namespace cppcraft {

Mesh Mesher::generateMesh(const Chunk& chunk) {
    Mesh mesh;

    // Iterate through all blocks in the chunk
    for (int y = 0; y < Chunk::CHUNK_SIZE_Y; y++) {
        for (int z = 0; z < Chunk::CHUNK_SIZE_Z; z++) {
            for (int x = 0; x < Chunk::CHUNK_SIZE_X; x++) {
                const Block& block = chunk.getBlock(x, y, z);
                
                // Skip air blocks
                if (block.isAir()) {
                    continue;
                }
                
                // Check all 6 directions for neighbors
                for (int dir = 0; dir < 6; dir++) {
                    if (isNeighborVisible(chunk, x, y, z, dir)) {
                        // Generate face for this direction
                        generateFace(mesh, chunk, x, y, z, dir);
                    }
                }
            }
        }
    }

    return mesh;
}

bool Mesher::isNeighborVisible(const Chunk& chunk, int x, int y, int z, int dirIndex) const {
    // Calculate neighbor coordinates
    int nx = x + static_cast<int>(DIRECTIONS[dirIndex].x);
    int ny = y + static_cast<int>(DIRECTIONS[dirIndex].y);
    int nz = z + static_cast<int>(DIRECTIONS[dirIndex].z);
    
    // Check if neighbor is within chunk bounds
    if (chunk.isInBounds(nx, ny, nz)) {
        // If neighbor is air, face is visible
        return chunk.getBlock(nx, ny, nz).isAir();
    }
    
    // Neighbor is outside chunk, temporarily assume visible (can be improved with ChunkManager)
    return true;
}

void Mesher::generateFace(Mesh& mesh, const Chunk& chunk, int x, int y, int z, int dirIndex) const {
    // Get block type
    const Block& block = chunk.getBlock(x, y, z);
    uint32_t blockId = static_cast<uint32_t>(block.getType());
    
    // Get chunk world position
    glm::vec3 chunkPos = chunk.getWorldPosition();
    
    // Block world position
    float wx = chunkPos.x + static_cast<float>(x);
    float wy = chunkPos.y + static_cast<float>(y);
    float wz = chunkPos.z + static_cast<float>(z);
    
    // Face normal
    glm::vec3 normal = NORMALS[dirIndex];
    
    // Generate 4 vertices for the quad based on direction
    // Texture coordinates are in 0.0 to 1.0 range, corresponding to a single texture in the atlas
    std::array<Vertex, 4> vertices;
    
    switch (dirIndex) {
        case 0: // Right
        {
            vertices[0] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
        case 1: // Left
        {
            vertices[0] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
        case 2: // Up
        {
            vertices[0] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
        case 3: // Down
        {
            vertices[0] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
        case 4: // Front
        {
            vertices[0] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz + 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz + 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
        case 5: // Back
        {
            vertices[0] = {glm::vec3(wx - 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(1.0f, 1.0f), normal, blockId};
            vertices[1] = {glm::vec3(wx - 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(1.0f, 0.0f), normal, blockId};
            vertices[2] = {glm::vec3(wx + 0.5f, wy + 0.5f, wz - 0.5f), glm::vec2(0.0f, 0.0f), normal, blockId};
            vertices[3] = {glm::vec3(wx + 0.5f, wy - 0.5f, wz - 0.5f), glm::vec2(0.0f, 1.0f), normal, blockId};
            break;
        }
    }
    
    // Add quad to mesh
    mesh.addQuad(vertices);
}

} // namespace cppcraft

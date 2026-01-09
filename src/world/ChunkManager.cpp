#include <world/ChunkManager.h>
#include <world/Block.h>
#include <cmath>

namespace cppcraft {

float noise(float x, float z) {
    return (sin(x * 0.1f) + sin(z * 0.1f) + sin(sqrt(x * x + z * z) * 0.1f)) * 0.5f;
}

float fbm(float x, float z, int octaves, float persistence) {
    float total = 0.0f;
    float frequency = 0.1f;
    float amplitude = 1.0f;
    float maxValue = 0.0f;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2.0f;
    }
    
    return total / maxValue;
}

ChunkManager::ChunkManager() {
}

Chunk& ChunkManager::getChunk(int chunkX, int chunkZ) {
    uint64_t key = getChunkKey(chunkX, chunkZ);
    auto it = chunks.find(key);
    if (it != chunks.end()) {
        return *it->second;
    }
    
    auto chunk = std::make_unique<Chunk>(Chunk::Position(chunkX, chunkZ));
    generateChunk(*chunk);
    
    Chunk& chunkRef = *chunk;
    chunks[key] = std::move(chunk);
    
    return chunkRef;
}

bool ChunkManager::hasChunk(int chunkX, int chunkZ) const {
    uint64_t key = getChunkKey(chunkX, chunkZ);
    return chunks.find(key) != chunks.end();
}

void ChunkManager::generateChunk(Chunk& chunk) {
    const Chunk::Position& pos = chunk.getPosition();
    
    for (int y = 0; y < Chunk::CHUNK_SIZE_Y; y++) {
        for (int z = 0; z < Chunk::CHUNK_SIZE_Z; z++) {
            for (int x = 0; x < Chunk::CHUNK_SIZE_X; x++) {
                int worldX = pos.x * Chunk::CHUNK_SIZE_X + x;
                int worldZ = pos.z * Chunk::CHUNK_SIZE_Z + z;
                
                float height = fbm(static_cast<float>(worldX), static_cast<float>(worldZ), 4, 0.5f);
                int surfaceHeight = static_cast<int>((height + 1.0f) * 64.0f);
                
                Block::Type blockType = Block::Type::AIR;
                if (y < surfaceHeight) {
                    if (y < surfaceHeight - 3) {
                        blockType = Block::Type::STONE;
                    } else if (y < surfaceHeight - 1) {
                        blockType = Block::Type::DIRT;
                    } else {
                        blockType = Block::Type::GRASS;
                    }
                }
                
                chunk.setBlock(x, y, z, blockType);
            }
        }
    }
}

Mesh ChunkManager::generateChunkMesh(const Chunk& chunk) {
    return mesher.generateMesh(chunk);
}

} // namespace cppcraft

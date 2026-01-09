#pragma once

#include <unordered_map>
#include <memory>
#include <world/Chunk.h>
#include <mesher/Mesher.h>
#include <mesher/Mesh.h>

namespace cppcraft {

class ChunkManager {
public:
    ChunkManager();
    ~ChunkManager() = default;

    // Disable copy and move operations
    ChunkManager(const ChunkManager&) = delete;
    ChunkManager& operator=(const ChunkManager&) = delete;
    ChunkManager(ChunkManager&&) = delete;
    ChunkManager& operator=(ChunkManager&&) = delete;

    // Get or create chunk
    Chunk& getChunk(int chunkX, int chunkZ);
    
    // Check if chunk exists
    bool hasChunk(int chunkX, int chunkZ) const;
    
    // Generate chunk terrain
    void generateChunk(Chunk& chunk);
    
    // Generate mesh for chunk
    Mesh generateChunkMesh(const Chunk& chunk);
    
    // Get all chunks
    const std::unordered_map<uint64_t, std::unique_ptr<Chunk>>& getChunks() const {
        return chunks;
    }
    
    // Convert chunk coordinates to unique key
    static uint64_t getChunkKey(int chunkX, int chunkZ) {
        return (static_cast<uint64_t>(chunkX) << 32) | static_cast<uint64_t>(chunkZ);
    }

private:
    // Chunk storage
    std::unordered_map<uint64_t, std::unique_ptr<Chunk>> chunks;
    
    // Mesh generator
    Mesher mesher;
};

} // namespace cppcraft
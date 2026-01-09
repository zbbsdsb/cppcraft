﻿#include <world/Chunk.h>
#include <stdexcept>

namespace cppcraft {

Chunk::Chunk(const Position& pos) : position(pos), modified(false) {
    reset();
}

Block& Chunk::getBlock(int x, int y, int z) {
    if (!isInBounds(x, y, z)) {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    return blocks[getIndex(x, y, z)];
}

const Block& Chunk::getBlock(int x, int y, int z) const {
    if (!isInBounds(x, y, z)) {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    return blocks[getIndex(x, y, z)];
}

void Chunk::setBlock(int x, int y, int z, Block::Type type) {
    if (!isInBounds(x, y, z)) {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    blocks[getIndex(x, y, z)].setType(type);
    modified = true;
}

void Chunk::setBlock(int x, int y, int z, const Block& block) {
    if (!isInBounds(x, y, z)) {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    blocks[getIndex(x, y, z)] = block;
    modified = true;
}

bool Chunk::isInBounds(int x, int y, int z) const {
    return x >= 0 && x < CHUNK_SIZE_X &&
           y >= 0 && y < CHUNK_SIZE_Y &&
           z >= 0 && z < CHUNK_SIZE_Z;
}

glm::vec3 Chunk::getWorldPosition() const {
    return glm::vec3(
        static_cast<float>(position.x * CHUNK_SIZE_X),
        0.0f,
        static_cast<float>(position.z * CHUNK_SIZE_Z)
    );
}

void Chunk::reset() {
    // Initialize all blocks to air
    for (auto& block : blocks) {
        block = Block(Block::Type::AIR);
    }
    modified = false;
}

int Chunk::getIndex(int x, int y, int z) const {
    // Convert 3D coordinates to 1D index: x + z*X_SIZE + y*X_SIZE*Z_SIZE
    return x + z * CHUNK_SIZE_X + y * CHUNK_SIZE_X * CHUNK_SIZE_Z;
}

} // namespace cppcraft

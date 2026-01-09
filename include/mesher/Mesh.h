#pragma once

#include <vector>
#include <array>
#include <glm/glm.hpp>

namespace cppcraft {

struct Vertex {
    glm::vec3 position;
    glm::vec2 texCoord;
    glm::vec3 normal;
    uint32_t blockId;
};

class Mesh {
public:
    Mesh() = default;
    ~Mesh() = default;

    // Disable copy operations
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&&) = default;
    Mesh& operator=(Mesh&&) = default;

    // Add vertices and indices
    void addVertex(const Vertex& vertex);
    void addIndex(uint32_t index);
    void addQuad(const std::array<Vertex, 4>& vertices);

    // Get data
    const std::vector<Vertex>& getVertices() const { return vertices; }
    const std::vector<uint32_t>& getIndices() const { return indices; }
    size_t getVertexCount() const { return vertices.size(); }
    size_t getIndexCount() const { return indices.size(); }
    size_t getTriangleCount() const { return indices.size() / 3; }

    // Clear data
    void clear();
    bool isEmpty() const { return vertices.empty() && indices.empty(); }

private:
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

} // namespace cppcraft
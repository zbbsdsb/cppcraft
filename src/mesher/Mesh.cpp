#include <mesher/Mesh.h>

namespace cppcraft {

void Mesh::addVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}

void Mesh::addIndex(uint32_t index) {
    indices.push_back(index);
}

void Mesh::addQuad(const std::array<Vertex, 4>& vertices) {
    // Add 4 vertices
    uint32_t baseIndex = static_cast<uint32_t>(this->vertices.size());
    this->vertices.insert(this->vertices.end(), vertices.begin(), vertices.end());
    
    // Add indices for two triangles: 0, 1, 2 and 0, 2, 3
    indices.push_back(baseIndex + 0);
    indices.push_back(baseIndex + 1);
    indices.push_back(baseIndex + 2);
    indices.push_back(baseIndex + 0);
    indices.push_back(baseIndex + 2);
    indices.push_back(baseIndex + 3);
}

void Mesh::clear() {
    vertices.clear();
    indices.clear();
}

} // namespace cppcraft

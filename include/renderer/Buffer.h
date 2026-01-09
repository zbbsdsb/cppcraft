#pragma once

#include <vector>
#include <cstdint>
#include <GL/glew.h>

namespace cppcraft {

class Buffer {
public:
    enum class BufferType {
        VERTEX,   // VBO
        INDEX,    // IBO
        UNIFORM   // UBO
    };

    enum class UsageType {
        STATIC_DRAW,
        DYNAMIC_DRAW,
        STREAM_DRAW
    };

    Buffer();
    ~Buffer();

    // Disable copy and move operations
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    Buffer(Buffer&&) = delete;
    Buffer& operator=(Buffer&&) = delete;

    // VAO operations
    void bindVAO() const;
    void unbindVAO() const;

    // VBO operations
    void createVBO(const void* data, size_t size, UsageType usage = UsageType::STATIC_DRAW);
    void updateVBO(const void* data, size_t size, size_t offset = 0);
    void bindVBO() const;
    void unbindVBO() const;

    // IBO operations
    void createIBO(const void* data, size_t size, UsageType usage = UsageType::STATIC_DRAW);
    void updateIBO(const void* data, size_t size, size_t offset = 0);
    void bindIBO() const;
    void unbindIBO() const;

    // Vertex attribute layout
    void setVertexAttribPointer(uint32_t index, int size, int type, bool normalized, size_t stride, size_t offset);
    void enableVertexAttribArray(uint32_t index);
    void disableVertexAttribArray(uint32_t index);

    // Getters
    uint32_t getVAO() const { return vao; }
    uint32_t getVBO() const { return vbo; }
    uint32_t getIBO() const { return ibo; }
    size_t getIndexCount() const { return indexCount; }

private:
    uint32_t vao;   // Vertex Array Object
    uint32_t vbo;   // Vertex Buffer Object
    uint32_t ibo;   // Index Buffer Object
    size_t indexCount; // Number of indices

    GLenum getGLBufferType(BufferType type) const;
    GLenum getGLUsageType(UsageType usage) const;
};

} // namespace cppcraft

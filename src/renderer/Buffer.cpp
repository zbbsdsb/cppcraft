﻿#include <renderer/Buffer.h>
#include <GL/glew.h>
#include <stdexcept>

namespace cppcraft {

Buffer::Buffer() : vao(0), vbo(0), ibo(0), indexCount(0) {
    // 创建VAO
    glGenVertexArrays(1, &vao);
    if (vao == 0) {
        throw std::runtime_error("Failed to create VAO");
    }

    // 绑定VAO
    bindVAO();

    // 创建VBO
    glGenBuffers(1, &vbo);
    if (vbo == 0) {
        glDeleteVertexArrays(1, &vao);
        throw std::runtime_error("Failed to create VBO");
    }

    // 创建IBO
    glGenBuffers(1, &ibo);
    if (ibo == 0) {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        throw std::runtime_error("Failed to create IBO");
    }

    // 解绑VAO
    unbindVAO();
}

Buffer::~Buffer() {
    if (ibo) {
        glDeleteBuffers(1, &ibo);
        ibo = 0;
    }
    if (vbo) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
    if (vao) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
}

void Buffer::bindVAO() const {
    glBindVertexArray(vao);
}

void Buffer::unbindVAO() const {
    glBindVertexArray(0);
}

void Buffer::createVBO(const void* data, size_t size, UsageType usage) {
    bindVBO();
    glBufferData(GL_ARRAY_BUFFER, size, data, getGLUsageType(usage));
    unbindVBO();
}

void Buffer::updateVBO(const void* data, size_t size, size_t offset) {
    bindVBO();
    glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
    unbindVBO();
}

void Buffer::bindVBO() const {
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
}

void Buffer::unbindVBO() const {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Buffer::createIBO(const void* data, size_t size, UsageType usage) {
    bindIBO();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, getGLUsageType(usage));
    // 假设索引是uint32_t类型
    indexCount = size / sizeof(uint32_t);
    unbindIBO();
}

void Buffer::updateIBO(const void* data, size_t size, size_t offset) {
    bindIBO();
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset, size, data);
    unbindIBO();
}

void Buffer::bindIBO() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
}

void Buffer::unbindIBO() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Buffer::setVertexAttribPointer(uint32_t index, int size, int type, bool normalized, size_t stride, size_t offset) {
    bindVAO();
    bindVBO();
    glVertexAttribPointer(index, size, type, normalized ? GL_TRUE : GL_FALSE, static_cast<GLsizei>(stride), reinterpret_cast<const void*>(offset));
    unbindVBO();
    unbindVAO();
}

void Buffer::enableVertexAttribArray(uint32_t index) {
    bindVAO();
    glEnableVertexAttribArray(index);
    unbindVAO();
}

void Buffer::disableVertexAttribArray(uint32_t index) {
    bindVAO();
    glDisableVertexAttribArray(index);
    unbindVAO();
}

GLenum Buffer::getGLBufferType(BufferType type) const {
    switch (type) {
        case BufferType::VERTEX: return GL_ARRAY_BUFFER;
        case BufferType::INDEX: return GL_ELEMENT_ARRAY_BUFFER;
        case BufferType::UNIFORM: return GL_UNIFORM_BUFFER;
        default: throw std::runtime_error("Invalid buffer type");
    }
}

GLenum Buffer::getGLUsageType(UsageType usage) const {
    switch (usage) {
        case UsageType::STATIC_DRAW: return GL_STATIC_DRAW;
        case UsageType::DYNAMIC_DRAW: return GL_DYNAMIC_DRAW;
        case UsageType::STREAM_DRAW: return GL_STREAM_DRAW;
        default: throw std::runtime_error("Invalid usage type");
    }
}

} // namespace cppcraft

﻿#include <renderer/Texture.h>
#include <external/stb_image.h>
#include <GL/glew.h>
#include <iostream>

namespace cppcraft {

Texture::Texture() : textureID(0), width(0), height(0), channels(0) {
}

Texture::~Texture() {
    if (textureID > 0) {
        glDeleteTextures(1, &textureID);
        textureID = 0;
    }
}

bool Texture::loadFromFile(const std::string& path) {
    // 缈昏浆绾圭悊鍨傜洿鏂瑰悜
    stbi_set_flip_vertically_on_load(1);
    
    // 鍔犺浇绾圭悊鏁版嵁
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4); // 寮哄埗鍔犺浇4閫氶亾RGBA
    if (!data) {
        std::cerr << "Failed to load texture: " << path << std::endl;
        return false;
    }
    
    // 鍒涘缓绾圭悊
    if (textureID == 0) {
        glGenTextures(1, &textureID);
    }
    
    // 缁戝畾绾圭悊
    bind(0);
    
    // 璁剧疆绾圭悊鍙傛暟
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    
    // 涓婁紶绾圭悊鏁版嵁
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    
    // 閲婃斁绾圭悊鏁版嵁
    stbi_image_free(data);
    
    // 瑙ｇ粦绾圭悊
    unbind(0);
    
    std::cout << "Loaded texture: " << path << " (" << width << "x" << height << ")" << std::endl;
    return true;
}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, textureID);
}

void Texture::unbind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::setWrapMode(int wrapS, int wrapT) {
    bind(0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
    unbind(0);
}

void Texture::setFilterMode(int minFilter, int magFilter) {
    bind(0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
    unbind(0);
}

} // namespace cppcraft

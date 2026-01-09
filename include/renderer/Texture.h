#pragma once

#include <string>

namespace cppcraft {

class Texture {
public:
    Texture();
    ~Texture();

    // Disable copy and move operations
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = delete;
    Texture& operator=(Texture&&) = delete;

    // Load texture from file
    bool loadFromFile(const std::string& path);
    
    // Bind and unbind texture
    void bind(unsigned int unit = 0) const;
    void unbind(unsigned int unit = 0) const;
    
    // Get texture ID
    unsigned int getTextureID() const { return textureID; }
    
    // Get texture dimensions
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    // Set texture parameters
    void setWrapMode(int wrapS, int wrapT);
    void setFilterMode(int minFilter, int magFilter);

private:
    unsigned int textureID;
    int width;
    int height;
    int channels;
};

} // namespace cppcraft
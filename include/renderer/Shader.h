#pragma once

#include <string>
#include <glm/glm.hpp>

namespace cppcraft {

class Shader {
public:
    Shader();
    ~Shader();

    // 绂佹澶嶅埗鍜岀Щ鍔?    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&&) = delete;
    Shader& operator=(Shader&&) = delete;

    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    void use() const;
    void unuse() const;

    // Uniform璁剧疆鏂规硶
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setMat3(const std::string& name, const glm::mat3& matrix) const;
    void setMat4(const std::string& name, const glm::mat4& matrix) const;

    unsigned int getProgramID() const { return program; }

private:
    unsigned int compileShader(unsigned int type, const std::string& source);
    void checkCompileErrors(unsigned int shader, const std::string& type);
    void checkLinkErrors(unsigned int program);

    unsigned int program;
};

} // namespace cppcraft

#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <GL/glew.h>   // <-- добавили

class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    void use() const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;

private:
    unsigned int ID;
    mutable std::unordered_map<std::string, int> uniformLocationCache; // mutable для изменения в const-методах

    int getUniformLocation(const std::string& name) const;
    void checkCompileErrors(unsigned int shader, const std::string& type);
};
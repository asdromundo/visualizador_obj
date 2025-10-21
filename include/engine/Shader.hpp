#pragma once
#include <string>
#include <glm/glm.hpp>
// #include <GL/gl.h>

class Shader
{
public:
    Shader();
    ~Shader();

    bool loadFromSource(const std::string &vertexSrc, const std::string &fragmentSrc);
    void use() const;
    unsigned int id() const { return m_id; }
    bool isValid() const { return m_valid; }
    const std::string &log() const { return m_log; }

    // Uniform helpers
    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    void setVec3(const std::string &name, float x, float y, float z) const;

private:
    unsigned int m_id = 0;
    bool m_valid = false;
    std::string m_log;
};

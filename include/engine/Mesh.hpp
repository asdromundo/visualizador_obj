#pragma once
#include <cstddef>
#include <GL/glew.h>
#include <string>

class Mesh
{
public:
    Mesh();
    ~Mesh();

    // Non-interleaved buffers: positions (3 floats per vert) and colors (3 floats per vert)
    bool setup(const float *positions, const float *colors, size_t vertexCount);
    bool setupFromOBJ(const std::string &path);
    void draw() const;
    size_t vertexCount() const { return m_vertexCount; }
    GLenum drawMode() const { return m_drawMode; }
    void setDrawMode(GLenum mode) { m_drawMode = mode; }

    // Bounds (min/max) per component for the loaded mesh (if available)
    const float *boundsMin() const { return m_min; }
    const float *boundsMax() const { return m_max; }

private:
    unsigned int m_vao = 0;
    unsigned int m_vboPos = 0;
    unsigned int m_vboColor = 0;
    size_t m_vertexCount = 0;
    GLenum m_drawMode = GL_TRIANGLES;
    float m_min[3] = {0, 0, 0};
    float m_max[3] = {0, 0, 0};
};

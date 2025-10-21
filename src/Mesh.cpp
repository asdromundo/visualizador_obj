#include "engine/Mesh.hpp"
#include <cstring>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

Mesh::Mesh() {}
Mesh::~Mesh()
{
    if (m_vboColor)
        glDeleteBuffers(1, &m_vboColor);
    if (m_vboPos)
        glDeleteBuffers(1, &m_vboPos);
    if (m_vao)
        glDeleteVertexArrays(1, &m_vao);
}

bool Mesh::setup(const float *positions, const float *colors, size_t vertexCount)
{
    m_vertexCount = vertexCount;
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vboPos);
    glGenBuffers(1, &m_vboColor);

    // Bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vboPos);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * 3 * sizeof(float), positions, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, m_vboColor);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * 3 * sizeof(float), colors, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    return true;
}

void Mesh::draw() const
{
    glBindVertexArray(m_vao);
    glDrawArrays(m_drawMode, 0, (GLsizei)m_vertexCount);
    glBindVertexArray(0);
}

bool Mesh::setupFromOBJ(const std::string &path)
{
    std::ifstream ifs(path);
    if (!ifs)
        return false;

    std::vector<float> vertices; // v x y z
    std::vector<int> indices;

    std::string line;
    while (std::getline(ifs, line))
    {
        if (line.empty())
            continue;
        std::istringstream iss(line);
        std::string tag;
        iss >> tag;
        if (tag == "v")
        {
            try
            {
                float x, y, z;
                iss >> x >> y >> z;
                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);
            }
            catch (const std::exception &e)
            {
                // Skip invalid vertex
                continue;
            }
        }
        else if (tag == "f")
        {
            // supports faces like: f v1 v2 v3 or f v1/vt1/vn1 ...
            std::vector<int> face;
            std::string vstr;
            while (iss >> vstr)
            {
                try
                {
                    std::istringstream viss(vstr);
                    int vi = 0;
                    if (vstr.find('/') != std::string::npos)
                    {
                        // parse number before first '/'
                        std::string num;
                        for (char ch : vstr)
                        {
                            if (ch == '/')
                                break;
                            num.push_back(ch);
                        }
                        vi = std::stoi(num);
                    }
                    else
                    {
                        vi = std::stoi(vstr);
                    }
                    if (vi < 0)
                        vi = (int)vertices.size() / 3 + vi + 1;
                    face.push_back(vi - 1); // OBJ is 1-based
                }
                catch (const std::exception &e)
                {
                    // Skip invalid face vertex
                    continue;
                }
            }
            if (face.size() >= 3)
            {
                // triangulate polygon fan
                for (size_t i = 1; i + 1 < face.size(); ++i)
                {
                    indices.push_back(face[0]);
                    indices.push_back(face[i]);
                    indices.push_back(face[i + 1]);
                }
            }
        }
    }

    if (indices.empty() || vertices.empty())
        return false;

    // Build flat position array according to indices
    std::vector<float> posFlat;
    posFlat.reserve(indices.size() * 3);
    for (auto idx : indices)
    {
        if (idx < 0 || idx >= (int)(vertices.size() / 3))
            continue; // Skip invalid index
        posFlat.push_back(vertices[3 * idx + 0]);
        posFlat.push_back(vertices[3 * idx + 1]);
        posFlat.push_back(vertices[3 * idx + 2]);
    }

    // Compute original bounds before normalization
    if (!posFlat.empty())
    {
        m_min[0] = m_max[0] = posFlat[0];
        m_min[1] = m_max[1] = posFlat[1];
        m_min[2] = m_max[2] = posFlat[2];
        for (size_t i = 3; i < posFlat.size(); i += 3)
        {
            float x = posFlat[i], y = posFlat[i + 1], z = posFlat[i + 2];
            if (x < m_min[0])
                m_min[0] = x;
            if (x > m_max[0])
                m_max[0] = x;
            if (y < m_min[1])
                m_min[1] = y;
            if (y > m_max[1])
                m_max[1] = y;
            if (z < m_min[2])
                m_min[2] = z;
            if (z > m_max[2])
                m_max[2] = z;
        }
    }

    // Normalize coordinates to [-1, 1]
    if (!posFlat.empty())
    {
        // Find min/max
        float minx = posFlat[0], maxx = posFlat[0];
        float miny = posFlat[1], maxy = posFlat[1];
        float minz = posFlat[2], maxz = posFlat[2];
        for (size_t i = 3; i < posFlat.size(); i += 3)
        {
            float x = posFlat[i], y = posFlat[i + 1], z = posFlat[i + 2];
            if (x < minx)
                minx = x;
            if (x > maxx)
                maxx = x;
            if (y < miny)
                miny = y;
            if (y > maxy)
                maxy = y;
            if (z < minz)
                minz = z;
            if (z > maxz)
                maxz = z;
        }
        // Center
        float cx = (minx + maxx) / 2.0f;
        float cy = (miny + maxy) / 2.0f;
        float cz = (minz + maxz) / 2.0f;
        // Scale
        float sx = maxx - minx;
        if (sx == 0)
            sx = 1;
        float sy = maxy - miny;
        if (sy == 0)
            sy = 1;
        float sz = maxz - minz;
        if (sz == 0)
            sz = 1;
        float scale = 1.5f / std::max({sx, sy, sz}); // fit to [-1,1]
        for (size_t i = 0; i < posFlat.size(); i += 3)
        {
            posFlat[i] = (posFlat[i] - cx) * scale;
            posFlat[i + 1] = (posFlat[i + 1] - cy) * scale;
            posFlat[i + 2] = (posFlat[i + 2] - cz) * scale;
        }
    }

    // Compute colors based on height (z)
    std::vector<float> colors;
    if (!posFlat.empty())
    {
        float miny = posFlat[1];
        float maxy = posFlat[1];
        for (size_t i = 5; i < posFlat.size(); i += 3)
        {
            float y = posFlat[i + 1];
            if (y < miny)
                miny = y;
            if (y > maxy)
                maxy = y;
        }
        float mid = (miny + maxy) / 2.0f;
        colors.resize(posFlat.size());
        for (size_t i = 0; i < posFlat.size(); i += 3)
        {
            float y = posFlat[i + 1];
            float r = 0, g = 0, b = 0;
            if (y <= mid)
            {
                float t = (y - miny) / (mid - miny + 1e-9f);
                r = t;
                g = t;
                b = 1.0f - t;
            }
            else
            {
                float t = (y - mid) / (maxy - mid + 1e-9f);
                r = 1.0f;
                g = 1.0f - t;
                b = 0.0f;
            }
            colors[i] = r;
            colors[i + 1] = g;
            colors[i + 2] = b;
        }
    }

    // Upload to GPU
    return setup(posFlat.data(), colors.data(), posFlat.size() / 3);
}

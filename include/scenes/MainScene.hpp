#pragma once

#include "engine/Scene.hpp"
#include "engine/Shader.hpp"
#include <GLFW/glfw3.h>

class MainScene : public Scene
{
public:
    MainScene();
    void render(Renderer &renderer) override;
    void update(float deltaTime, GLFWwindow *window);

private:
    Shader m_shader;
    glm::vec3 m_cameraPos = glm::vec3(2.0f, 2.0f, 2.0f);
    float m_yaw = 0.0f;   // rotación horizontal
    float m_pitch = 0.0f; // rotación vertical
    float m_roll = 0.0f;  // rotación de balanceo
    float m_radius = 10.0f;
};

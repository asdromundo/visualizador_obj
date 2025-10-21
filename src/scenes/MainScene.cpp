// Implementación de MainScene como clase que hereda de Scene
#include "scenes/MainScene.hpp"
#include "engine/Mesh.hpp"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

MainScene::MainScene() : Scene(&m_shader)
{

    // Vertex Shader source code (GLSL 4.10)
    const char *vertexShaderSource = R"(
    #version 410 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;
    out vec3 vertexColor;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;

    void main()
    {
        gl_Position = projection * view * model * vec4(aPos, 1.0);
        vertexColor = aColor ;
    }
)";

    // Fragment Shader source code (GLSL 4.10)
    const char *fragmentShaderSource = R"(
    #version 410 core
    out vec4 FragColor;
    in vec3 vertexColor;

    void main()
    {
        FragColor = vec4(vertexColor, 1.0);
    }
)";

    if (!m_shader.loadFromSource(vertexShaderSource, fragmentShaderSource))
    {
        std::cerr << "Shader compile/link failed:\n"
                  << m_shader.log() << std::endl;
    }

    // Ejes X, Y, Z
    {
        float vertices[] = {
            -1.0f, 0.0f, 0.0f,
            1.0f, 0.0f, 0.0f,
            0.0f, -1.0f, 0.0f,
            0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, -1.0f,
            0.0f, 0.0f, 1.0f};

        float colors[] = {
            1.0f, 0.0f, 0.0f, // rojo X
            1.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, // verde Y
            0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 1.0f, // azul Z
            0.0f, 0.0f, 1.0f};

        addMesh(vertices, colors, 6, GL_LINES);
        // auto m = std::make_unique<Mesh>();
        // m->setup(vertices, colors, 6);
        // m->setDrawMode(GL_LINES);
    }
}

// Matrices para vista caballera
glm::mat4 model = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // rotar -90 en X para que Z sea up
glm::mat4 view = glm::lookAt(
    glm::vec3(2.0f, 2.0f, 2.0f), // posición de la cámara
    glm::vec3(0.0f, 0.0f, 0.0f), // mira al origen
    glm::vec3(0.0f, 0.0f, -1.0f) // up es Y
);
glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -5.0f, 5.0f); // ortogonal

void MainScene::render(Renderer &renderer)
{
    renderer.clear();
    renderer.setClearColor(0.08f, 0.04f, 0.08f, 1.0f);
    glFrontFace(GL_CCW); // Las caras frontales son las que tienen vértices en sentido antihorario
    glCullFace(GL_BACK); // Culling de caras traseras

    // Enviar matrices al shader
    m_shader.use();
    m_shader.setMat4("model", model);
    m_shader.setMat4("view", view);
    m_shader.setMat4("projection", projection);

    Scene::render(renderer);
}
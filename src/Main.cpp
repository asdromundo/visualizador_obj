#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "engine/Window.hpp"
#include "engine/Renderer.hpp"
#include "scenes/MainScene.hpp"
#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

int main()
{
    Window window(1080, 1080, "Visualizador de OBJ");

    Renderer renderer;
    if (!renderer.init())
    {
        std::cerr << "Failed to init renderer" << std::endl;
        return 1;
    }

    MainScene *scene = new MainScene();

    // Buscar archivos .obj en ./models
    std::vector<std::string> models;
    for (auto &p : fs::directory_iterator("assets/models"))
    {
        if (!p.is_regular_file())
            continue;
        if (p.path().extension() == ".obj")
            models.push_back(p.path().string());
    }
    if (models.empty())
    {
        std::cout << "No OBJ models found in ./models — using built-in shapes" << std::endl;
    }

    // Simple key handling via polling inside the loop
    int currentModel = 0;
    GLenum drawModes[] = {GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_LINE_LOOP};
    int drawModeIndex = 0; // start with points

    // Render loop
    while (window.isOpen())
    {
        window.pollEvents();

        // input
        if (glfwGetKey(window.native(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
            window.close();
        // change draw mode keys: 1..6
        for (int k = GLFW_KEY_1; k <= GLFW_KEY_6; ++k)
        {
            if (glfwGetKey(window.native(), k) == GLFW_PRESS)
            {
                drawModeIndex = k - GLFW_KEY_1;
                // set draw mode for all meshes, except the first (axes)
                for (size_t i = 1; i < scene->meshes.size(); ++i)
                {
                    scene->meshes[i]->setDrawMode(drawModes[drawModeIndex]);
                }
            }
        }
        // next model: N key
        if (glfwGetKey(window.native(), GLFW_KEY_N) == GLFW_PRESS)
        {
            if (!models.empty())
            {
                currentModel = (currentModel + 1) % models.size();
                std::cout << "Loading model: " << models[currentModel] << std::endl;
                // clear current meshes and load model
                if (scene->meshes.size() > 1)
                    scene->meshes.pop_back();
                auto mesh = std::make_unique<Mesh>();
                if (mesh->setupFromOBJ(models[currentModel]))
                {
                    mesh->setDrawMode(drawModes[drawModeIndex]);
                    std::cout << "Nombre: " << models[currentModel] << std::endl;
                    std::cout << "Número de vértices: " << mesh->vertexCount() << std::endl;
                    const float *minb = mesh->boundsMin();
                    const float *maxb = mesh->boundsMax();
                    std::cout << "Mínimos: X=" << minb[0] << ", Y=" << minb[1] << ", Z=" << minb[2] << std::endl;
                    std::cout << "Máximos: X=" << maxb[0] << ", Y=" << maxb[1] << ", Z=" << maxb[2] << std::endl;
                    scene->meshes.push_back(std::move(mesh));
                }
                else
                {
                    std::cerr << "Failed to load OBJ: " << models[currentModel] << std::endl;
                }
            }
        }
        scene->update(0.016f, window.native());
        scene->render(renderer);

        window.swapBuffers();
    }

    return 0;
}
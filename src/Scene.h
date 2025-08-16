#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <gmbp/Map.hpp>
#include <gmbp/Shader.hpp>
#include <gmbp/Colour.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <powernap/powernap.hpp>

#include "Cell.h"

class Scene
{
public:
    Scene(GLFWwindow* window);

private:
    GLFWwindow* m_window = nullptr;
    gmbp::Map m_map{ 160, 90, 8, gmbp::Colour::black() };
    Shader m_shader{ "shaders/default.vert", "shaders/default.frag" };
    glm::mat4 m_camera = glm::ortho(0.f, 1280.f, 720.f, 0.f, 0.1f, 100.f);

    std::vector<Cell> m_cells;
    std::vector<Cell> m_displayCells;
    
    bool m_simRunning = false;
    bool m_isSpaceHeld = false;

private:
    void start();
    void handleInput();
    void update();
    void render();
    void shutdown();
};
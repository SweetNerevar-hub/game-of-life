#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <gmbp/Map.hpp>

#include "Simulation.h"
#include "SparseSim.h"

class Scene
{
public:
    Scene(GLFWwindow* window);

private:
    GLFWwindow* m_window = nullptr;
    gmbp::Map m_map{ 1920, 1080,1, gmbp::Colour::black() };
    Shader m_shader{ "shaders/default.vert", "shaders/default.frag" };
    glm::mat4 m_camera = glm::ortho(0.f, 1920.f, 1080.f, 0.f, 0.1f, 100.f);

    Simulation m_simulation{ m_map };
    //SparseSim m_simulation{ m_map };

    bool m_isSpaceHeld = false;

    double t = 0.0;

private:
    void start();
    void handleInput();
    void update();
    void render();
    void shutdown();

    const glm::ivec2 mousePos() const;
};
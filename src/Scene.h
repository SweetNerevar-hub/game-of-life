#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <gmbp/Map.hpp>
#include <gmbp/Shader.hpp>
#include <gmbp/Colour.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Simulation.h"

class Scene
{
public:
    Scene(GLFWwindow* window);

private:
    GLFWwindow* m_window = nullptr;
    gmbp::Map m_map{ 640, 360, 2, gmbp::Colour::black() };
    Shader m_shader{ "shaders/default.vert", "shaders/default.frag" };
    glm::mat4 m_camera = glm::ortho(0.f, 1280.f, 720.f, 0.f, 0.1f, 100.f);

    Simulation m_simulation{ &m_map };

    bool m_isSpaceHeld = false;

    double t = 0.0;

private:
    void start();
    void handleInput();
    void update();
    void render();
    void shutdown();
};
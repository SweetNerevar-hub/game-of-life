#include "Scene.h"

#include <powernap/powernap.hpp>
#include <chrono>

Scene::Scene(GLFWwindow* window) :
    m_window(window)
{
    start();
}

void Scene::start()
{
    glm::mat4 view(1);
    view = glm::translate(view, glm::vec3(0.f, 0.f, -1.f));

    m_shader.use();
    m_shader.setMat4("projection", m_camera);
    m_shader.setMat4("view", view);

    m_map.showGridLines(false);
    m_map.setGridLineColour(gmbp::Colour::ocean());

    pn::powernap frameLimiter { 20 };

    while (!glfwWindowShouldClose(m_window))
    {
        frameLimiter.frameStart();
        auto start = std::chrono::high_resolution_clock::now();

        handleInput();

        if (m_simulation.isRunning)
        {
            m_map.clearMap();
        }

        update();
        render();

        frameLimiter.sleep();

        auto end = std::chrono::high_resolution_clock::now();
        double duration = std::chrono::duration<double>(end - start).count();
        t += duration;
        if (t >= 1.0)
        {
            printf("Cells: %u\n", m_simulation.size());
            printf("FPS: %.1f\n", 1.f / duration);
            t = 0.0;
        }
    }

    shutdown();
}

void Scene::handleInput()
{
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(m_window, true);
    }

    else if (glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_PRESS)
    {
        m_simulation.setRandomCells();
    }

    else if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        if (!m_isSpaceHeld)
        {
            m_simulation.isRunning = !m_simulation.isRunning;
            //m_map.showGridLines(!m_simulation.isRunning);
            m_isSpaceHeld = true;
        }
    }

    else if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_RELEASE)
    {
        m_isSpaceHeld = false;
    }

    if (glfwGetMouseButton(m_window, 0) == GLFW_PRESS)
    {
        m_simulation.paintCells(mousePos(), 1);
    }

    else if (glfwGetMouseButton(m_window, 1) == GLFW_PRESS)
    {
        m_simulation.paintCells(mousePos(), 64);
    }
}

void Scene::update()
{
    if (m_simulation.isRunning)
    {
        m_simulation.update();
    }
}

void Scene::render()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);

    m_map.draw(m_shader);

    glfwSwapBuffers(m_window);
    glfwPollEvents();
}

void Scene::shutdown()
{
    glfwTerminate();
}

const glm::ivec2 Scene::mousePos() const
{
    double mx, my;
    glfwGetCursorPos(m_window, &mx, &my);

    bool isCursorWithinBounds = (mx <= m_map.getSizeInPixels().x && mx >= 0) && (my <= m_map.getSizeInPixels().y && my >= 0);
    if (!isCursorWithinBounds)
        return {0, 0};

    mx = std::trunc(mx) / m_map.getTileSize();
    my = std::trunc(my) / m_map.getTileSize();
    return { (gmbp::u32)mx, (gmbp::u32)my };
}
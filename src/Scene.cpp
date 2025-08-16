#include "Scene.h"

#include <thread>
#include <chrono>
#include <random>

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

    m_map.showGridLines(true);
    m_map.setGridLineColour(gmbp::Colour::ocean());

    for (gmbp::u32 i = 0; i < m_map.getSizeInTiles().x * m_map.getSizeInTiles().y; i++)
    {
        m_cells.emplace_back(Cell(i));
        m_displayCells.emplace_back(Cell(i));
    }

    pn::powernap frameLimiter { 10 };

    while (!glfwWindowShouldClose(m_window))
    {
        frameLimiter.frameStart();
        auto start = std::chrono::high_resolution_clock::now();

        handleInput();

        if (m_simRunning)
            update();
        
        render();

        frameLimiter.sleep();

        auto end = std::chrono::high_resolution_clock::now();
        double duration = std::chrono::duration<double>(end - start).count();
        printf("FPS: %.1f\n", 1.f/duration);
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
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, 1);

        for (gmbp::u32 i = 0; i < m_cells.size(); i++)
        {
            m_cells[i].setActive(m_map, dist(gen));
        }
    }

    else if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        if (!m_isSpaceHeld)
        {
            m_simRunning = !m_simRunning;
            m_map.showGridLines(!m_simRunning);
            m_isSpaceHeld = true;
        }
    }

    else if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_RELEASE)
    {
        m_isSpaceHeld = false;
    }

    if (glfwGetMouseButton(m_window, 0) == GLFW_PRESS)
    {
        double mx, my;
        glfwGetCursorPos(m_window, &mx, &my);

        bool isCursorWithinBounds = (mx <= m_map.getSizeInPixels().x && mx >= 0) && (my <= m_map.getSizeInPixels().y && my >= 0);
        if (!isCursorWithinBounds)
            return;

        mx = gmbp::u32(mx) / m_map.getTileSize();
        my = gmbp::u32(my) / m_map.getTileSize();

        m_cells[mx + my * m_map.getSizeInTiles().x].setActive(m_map, 1);
    }
}

void Scene::update()
{
    m_displayCells = m_cells;
    for (gmbp::u32 i = 0; i < m_cells.size(); i++)
    {
        gmbp::u8 nbrs = m_displayCells[i].numLiveNeighbours(m_displayCells, m_map);
        m_cells[i].update(nbrs, m_map);
    }
}

void Scene::render()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.1, 0.1, 0.1, 1);

    m_map.draw(m_shader);

    glfwSwapBuffers(m_window);
    glfwPollEvents();
}

void Scene::shutdown()
{
    glfwTerminate();
}
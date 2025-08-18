#include "Simulation.h"

#include "gmbp/Colour.hpp"
#include "gmbp/Vertex.hpp"

#include <random>

Simulation::Simulation(gmbp::Map* map) : 
    m_mapWidth(map->getSizeInTiles().x),
    m_map(map)
{
    m_cells.resize(m_map->getSizeInTiles().x * m_map->getSizeInTiles().y, Cell());
    m_displayCells.resize(m_map->getSizeInTiles().x * m_map->getSizeInTiles().y, Cell());
    m_arrSize = (gmbp::u32)m_cells.size();
}

void Simulation::update()
{
    m_displayCells = m_cells;
    for (gmbp::u32 i = 0; i < m_arrSize; i++)
    {
        gmbp::u8 nbrs = liveNeighbours(i);
        if (m_cells[i].isAlive == 1)
        {
            liveCells++;
            if (nbrs < 2 || nbrs > 3)
            {
                liveCells--;
                setCellState(i, 0);
            }
            else
            {
                makeTile(i);
            }
            
        }
        else
        {
            if (nbrs == 3)
            {
                liveCells++;
                setCellState(i, 1);
            }
        }
    }
    liveCells = 0;
}

gmbp::u8 Simulation::liveNeighbours(gmbp::u32 index)
{
    gmbp::u8 numAlive = 0;
    auto wrapIndex = [&](gmbp::u32 index)
    {
        return (index + m_arrSize) % m_arrSize;
    };
    
    for (int16_t n : m_nbrs)
    {
        numAlive += m_displayCells[wrapIndex(index + n)].isAlive;
    }
    return numAlive;
}

void Simulation::setCell(gmbp::u32 index)
{
    setCellState(index, 1);
}

void Simulation::setRandomCells()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    for (gmbp::u32 i = 0; i < m_arrSize; i++)
    {
        setCellState(i, dist(gen));
    }
}

void Simulation::setCellState(gmbp::u32 index, gmbp::u8 state)
{
    Cell& cell = m_cells[index];
    if (cell.isAlive == state)
    {
        return;
    }

    cell.isAlive = state;
    if (state == 1)
    {
        makeTile(index);
        return;
    }
    destroyTile(index);
}

void Simulation::makeTile(gmbp::u32 index)
{
    std::vector<gmbp::Vertex> vertices;
    vertices.resize(6);

    gmbp::u8 tileSize = m_map->getTileSize();
    glm::vec2 pos = { (index % m_mapWidth) * tileSize, std::trunc(index / m_mapWidth) * tileSize };

    vertices[0].position = { pos.x, pos.y };
    vertices[1].position = { pos.x, pos.y + tileSize };
    vertices[2].position = { pos.x + tileSize, pos.y };
    vertices[3].position = { pos.x + tileSize, pos.y };
    vertices[4].position = { pos.x, pos.y + tileSize };
    vertices[5].position = { pos.x + tileSize, pos.y + tileSize };

    vertices[0].colour = gmbp::Colour::white();
    vertices[1].colour = gmbp::Colour::white();
    vertices[2].colour = gmbp::Colour::white();
    vertices[3].colour = gmbp::Colour::white();
    vertices[4].colour = gmbp::Colour::white();
    vertices[5].colour = gmbp::Colour::white();

    m_map->addTile(vertices);
}

void Simulation::destroyTile(gmbp::u32 index)
{
    m_map->setTileColour(liveCells, gmbp::Colour::black());
}
#include "Simulation.h"

#include <random>

Simulation::Simulation(gmbp::Map& map) : 
    m_mapWidth(map.getSizeInTiles().x),
    m_map(map)
{
    m_cells.resize(m_map.getSizeInTiles().x * m_map.getSizeInTiles().y, Cell());
    m_displayCells.resize(m_map.getSizeInTiles().x * m_map.getSizeInTiles().y, Cell());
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
            m_liveCells++;
            if (nbrs < 2 || nbrs > 3)
                setCellState(i, 0);
            else
                m_map.createTile(i, gmbp::Colour::white());

            continue;
        }

        /* If cell is dead */
        if (nbrs == 3)
        {
            m_liveCells++;
            setCellState(i, 1);
        }
    }
    cellCount = m_liveCells;
    m_liveCells = 0;
}

const gmbp::u8 Simulation::liveNeighbours(gmbp::u32 index) const
{
    gmbp::u8 numAlive = 0;
    for (int16_t n : m_nbrs)
    {
        numAlive += m_displayCells[wrap(index + n)].isAlive;
    }
    return numAlive;
}

void Simulation::setCellState(gmbp::u32 index, gmbp::u8 state)
{
    Cell& cell = m_cells[index];
    if (cell.isAlive == state)
    {
        return;
    }

    cell.isAlive = state;
    state ? m_map.createTile(index, gmbp::Colour::white()) : 
            m_map.destroyTile(index, gmbp::Colour::black());
}

void Simulation::paintCells(const glm::ivec2& pos, const gmbp::u8 brushSize)
{
    gmbp::u32 index = pos.x + pos.y * m_mapWidth;
    
    if (brushSize == 1)
    {
        setCellState(index, 1);
        return;
    }

    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);
    
    int8_t hbs = std::round(brushSize / 2.0);
    for (int8_t i = -hbs; i < hbs; i++)
    {
        for (int8_t j = -hbs; j < hbs; j++)
        {
            setCellState(wrap(index + m_mapWidth * i + j), dist(gen));
        }
    }
}

void Simulation::setRandomCells()
{
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    for (gmbp::u32 i = 0; i < m_arrSize; i++)
    {
        setCellState(i, dist(gen));
    }
}
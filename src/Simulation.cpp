#include "Simulation.h"

Simulation::Simulation(gmbp::Map* map) : 
    m_mapWidth(map->getSizeInTiles().x),
    m_map(map)
{
    for (gmbp::u32 i = 0; i < m_map->getSizeInTiles().x * m_map->getSizeInTiles().y; i++)
    {
        Cell c;
        c.index = i;

        m_cells.emplace_back(c);
        m_displayCells.emplace_back(c);
    }

    m_arrSize = (gmbp::u32)m_cells.size();
}

void Simulation::update()
{
    m_displayCells = m_cells;
    for (gmbp::u32 i = 0; i < m_arrSize; i++)
    {
        gmbp::u8 nbrs = liveNeighbours(m_displayCells[i]);
        if (m_cells[i].isAlive == 1)
        {
            if (nbrs < 2 || nbrs > 3)
            {
                setCellState(m_cells[i], 0);
            }
        }
        else
        {
            if (nbrs == 3)
            {
                setCellState(m_cells[i], 1);
            }
        }
    }
}

gmbp::u8 Simulation::liveNeighbours(Cell& cell)
{
    gmbp::u8 numAlive = 0;
    auto wrapIndex = [&](gmbp::u32 index)
    {
        return (index + m_arrSize) % m_arrSize;
    };
    
    for (int16_t n : m_nbrs)
    {
        numAlive += m_displayCells[wrapIndex(cell.index + n)].isAlive;
    }
    return numAlive;
}

void Simulation::setCell(gmbp::u32 index)
{
    setCellState(m_cells[index], 1);
}

void Simulation::setRandomCells()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    for (Cell& c : m_cells)
    {
        setCellState(c, dist(gen));
    }
}

void Simulation::setCellState(Cell& cell, gmbp::u8 state)
{
    cell.isAlive = state;
    if (state == 1)
    {
        m_map->setTileColour(cell.index, gmbp::Colour::white());
        return;
    }

    m_map->setTileColour(cell.index, gmbp::Colour::black());
}
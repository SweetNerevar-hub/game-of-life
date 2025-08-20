#include "SparseSim.h"
#include "gmbp/Colour.hpp"

SparseSim::SparseSim(gmbp::Map& map) :
    m_map(map)
{
    m_cells.reserve(m_map.getSizeInTiles().x * m_map.getSizeInTiles().y);
    m_cellsNext.reserve(m_map.getSizeInTiles().x * m_map.getSizeInTiles().y);
    m_changeList.reserve(m_map.getSizeInTiles().x * m_map.getSizeInTiles().y);

    m_width = (gmbp::u16)m_map.getSizeInTiles().x;
    m_height = (gmbp::u16)m_map.getSizeInTiles().y;
}

void SparseSim::update()
{
    m_cellsNext.clear();
    m_changeList.clear();

    for (const auto& cell : m_cells)
    {
        m_changeList.insert(cell);
        addNeighboursToList(cell);
    }

    for (auto& cell : m_changeList)
    {
        gmbp::u8 liveNbrs = liveNeighbours(cell);
        gmbp::u8 alive = isCellLive(cell) == 1 & liveNbrs >= 2 & liveNbrs <= 3;
        gmbp::u8 born = isCellLive(cell) == 0 & liveNbrs == 3;
        gmbp::u8 state = alive | born;

        if (!state)
        {
            m_map.destroyTile(cell, gmbp::Colour::black());
            continue;
        }

        m_liveCells++;
        m_cellsNext.insert(cell);
        m_map.createTile(cell, gmbp::Colour::white());
    }
    m_cells = m_cellsNext;
    m_liveCells = 0;
}

const gmbp::u8 SparseSim::liveNeighbours(const glm::ivec2& pos) const
{
    gmbp::u8 numAlive = 0;
    for (const auto& n : m_nbrs)
    {
        numAlive += isCellLive(wrap(pos+n));
    }
    return numAlive;
}

const gmbp::u8 SparseSim::isCellLive(const glm::ivec2& pos) const
{
    return m_cells.count(pos);
}

void SparseSim::paintCells(const glm::ivec2& pos, const gmbp::u8 brushSize)
{
    if (brushSize == 1)
    {
        m_cells.insert(pos);
        m_map.createTile(pos, gmbp::Colour::white());
        addNeighboursToList(pos);
        return;
    }

    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    uint8_t hbs = brushSize / 2;
    for (int8_t i = -hbs; i < hbs; i++)
    {
        for (int8_t j = -hbs; j < hbs; j++)
        {
            if (dist(gen) == 0)
                continue;

            glm::ivec2 p{ pos.x + i, pos.y + j };
            m_cells.insert(p);
            m_map.createTile(p, gmbp::Colour::white());
            addNeighboursToList(p);
        }
    }
}

void SparseSim::setRandomCells()
{
    m_cells.clear();

    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    for (gmbp::u32 i = 0; i < m_width * m_height; i++)
    {
        if(dist(gen) == 1)
        {
            glm::ivec2 p{ i % m_width, i / m_width};
            m_cells.insert(p);
        }
    }
}

const glm::ivec2 SparseSim::wrap(const glm::ivec2& pos) const
{
    return 
    { 
        (pos.x % m_width + m_width) % m_width, 
        (pos.y % m_height + m_height) % m_height 
    };
}

void SparseSim::addNeighboursToList(const glm::ivec2& pos)
{
    for (const auto& n : m_nbrs)
    {
        m_changeList.insert(wrap(pos + n));
    }
}
#pragma once

#include <gmbp/Map.hpp>

#include <random>
#include <vector>

class Simulation
{
    struct Cell
    {
        gmbp::u8 isAlive = 0;
    };

public:
    Simulation(gmbp::Map& map);

    void update();
    void paintCells(const glm::ivec2& pos, const gmbp::u8 brushSize = 1);
    void setRandomCells();

    const gmbp::u32 size() const { return cellCount; }

    bool isRunning = false;

private:
    gmbp::Map& m_map;
    std::vector<Cell> m_cells;
    std::vector<Cell> m_displayCells;

    std::random_device rd;
    
    gmbp::u32 m_arrSize = 0;
    gmbp::u32 m_liveCells = 0;
    gmbp::u32 cellCount = 0;
    gmbp::u16 m_mapWidth = 0;
    int32_t m_nbrs[8] = { -m_mapWidth - 1, -m_mapWidth, -m_mapWidth + 1, -1, 1, m_mapWidth - 1, m_mapWidth, m_mapWidth + 1 };

private:
    const gmbp::u8 liveNeighbours(gmbp::u32 index) const;
    const gmbp::u32 wrap(gmbp::u32 index) const { return (index + m_arrSize) % m_arrSize; }
    void setCellState(gmbp::u32 index, gmbp::u8 state);
};
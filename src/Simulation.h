#pragma once

#include <gmbp/Typedefs.hpp>
#include <gmbp/Colour.hpp>
#include <gmbp/Map.hpp>

#include <vector>

class Simulation
{
    struct Cell
    {
        gmbp::u8 isAlive = 0;
    };

public:
    Simulation(gmbp::Map* map);

    void update();
    void setCell(gmbp::u32 index);
    void setRandomCells();
    
    bool isRunning = false;

private:
    std::vector<Cell> m_cells;
    std::vector<Cell> m_displayCells;
    
    gmbp::Map* m_map;

    gmbp::u32 m_arrSize = 0;
    gmbp::u16 m_mapWidth = 0;

    int32_t m_nbrs[8] = { -m_mapWidth - 1, -m_mapWidth, -m_mapWidth + 1, -1, 1, m_mapWidth - 1, m_mapWidth, m_mapWidth + 1 };

    gmbp::u32 liveCells = 0;

private:
    gmbp::u8 liveNeighbours(gmbp::u32 index);
    void setCellState(gmbp::u32 index, gmbp::u8 state);
    void makeTile(gmbp::u32 index);
    void destroyTile(gmbp::u32 index);
};
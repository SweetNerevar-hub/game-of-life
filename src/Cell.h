#pragma once

#include <gmbp/Map.hpp>
#include <gmbp/Typedefs.hpp>

#include <vector>

class Cell
{
public:
    Cell(gmbp::u32 index);

    void update(gmbp::u8 liveNbrs, gmbp::Map& map);
    void setActive(gmbp::Map& map, gmbp::u8 isActive);
    gmbp::u8 numLiveNeighbours(std::vector<Cell>& cells, gmbp::Map& map);

    gmbp::u8 isAlive = 0;

private:
    gmbp::u32 m_index = 0;
};
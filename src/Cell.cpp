#include "Cell.h"

Cell::Cell(gmbp::u32 index) : 
    m_index(index)
{
}

void Cell::update(gmbp::u8 liveNbrs, gmbp::Map& map)
{
    if (isAlive == 1)
    {
        if (liveNbrs < 2 || liveNbrs > 3)
        {
            setActive(map, 0);
        }
    }

    else
    {
        if (liveNbrs == 3)
        {
            setActive(map, 1);
        }
    }
}

void Cell::setActive(gmbp::Map& map, gmbp::u8 isActive)
{
    isAlive = isActive;
    if (isAlive == 1)
    {
        map.setTileColour(m_index, gmbp::Colour::white());
    }
        
    else
    {
        map.setTileColour(m_index, gmbp::Colour::black());
    }
}

gmbp::u8 Cell::numLiveNeighbours(std::vector<Cell>& cells, gmbp::Map& map)
{
    gmbp::u16 mapWidth = (gmbp::u16)map.getSizeInTiles().x;
    gmbp::u32 size = (gmbp::u32)cells.size();
    gmbp::u8 numAlive = 0;

    auto wrapIndex = [&](gmbp::u32 index)
    {
        return (index + size) % size;
    };

    int32_t nbrs[8] = { -mapWidth - 1, -mapWidth, -mapWidth + 1, -1, 1, mapWidth - 1, mapWidth, mapWidth + 1 };

    for (int16_t n : nbrs)
    {
        numAlive += cells[wrapIndex(m_index + n)].isAlive;
    }

    return numAlive;
}
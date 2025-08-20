#pragma once

#include <glm/glm.hpp>
#include <glm/fwd.hpp>

#include <gmbp/Map.hpp>

#include <unordered_set>
#include <random>

struct Hash
{
    size_t operator()(const glm::ivec2& v) const
    {
        return int64_t(v.y << sizeof(int32_t) | v.x);
    }
};

class SparseSim
{
public:
    SparseSim(gmbp::Map& map);

    void update();
    void paintCells(const glm::ivec2& pos, const gmbp::u8 brushSize = 1);
    void setRandomCells();

    const gmbp::u32 size() const { return m_cells.size(); }

    bool isRunning = false;

private:
    gmbp::Map& m_map;

    std::unordered_set<glm::ivec2, Hash> m_cells;
    std::unordered_set<glm::ivec2, Hash> m_cellsNext;
    std::unordered_set<glm::ivec2, Hash> m_changeList;

    std::random_device rd;

    glm::ivec2 m_nbrs[8] = { { -1, -1 }, { 0, -1 }, { 1, -1 }, { -1, 0 },{ 1, 0 },{ -1, 1 },{ 0, 1 },{ 1, 1 } };
    gmbp::u32 m_liveCells = 0;
    gmbp::u16 m_width = 0;
    gmbp::u16 m_height = 0;
    
private:
    const gmbp::u8 isCellLive(const glm::ivec2& pos) const;
    const gmbp::u8 liveNeighbours(const glm::ivec2& pos) const;
    const glm::ivec2 wrap(const glm::ivec2& pos) const;
    void addNeighboursToList(const glm::ivec2& pos);
};
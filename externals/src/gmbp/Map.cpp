#include "gmbp/Map.hpp"

namespace gmbp
{
    Map::Map(u64 width, u64 height, u8 tileSize, Colour defaultColour) :
        m_width(width),
        m_height(height),
        m_tileSize(tileSize),
        m_defaultColour(defaultColour)
    {
        m_tilesVA.reserve(m_width * m_height * 6);
        plotGridLines(Colour::ocean());
    }

    void Map::draw(Shader shader)
    {
        m_tilesVA.draw(shader);
        if (m_showGridLines)
        {
            m_gridLines.draw(shader);
        }
    }

    void Map::buildMap()
    {
        if (m_tilesVA.length() > 0)
            m_tilesVA.clear();

        for (u16 y = 0; y < m_height; y++)
        {
            for (u16 x = 0; x < m_width; x++)
            {
                createTile({ x, y }, m_defaultColour);
            }
        }
    }

    void Map::clearMap(const Colour clearColour)
    {
        for (u64 i = 0; i < m_tilesVA.length(); i++)
        {
            m_tilesVA[i].colour = clearColour;
        }
    }

    void Map::clearMap()
    {
        m_tilesVA.clear();
    }

    void Map::plotGridLines(Colour colour)
    {
        if (m_gridLines.length() > 0)
            m_gridLines.clear();

        for (u16 i = 1; i < m_width; i++)
        {
            Vertex vTop;
            vTop.position = glm::vec2{ i * m_tileSize, 0.f };
            vTop.colour = colour;

            Vertex vBot;
            vBot.position = glm::vec2{ i * m_tileSize, m_height * m_tileSize };
            vBot.colour = colour;

            m_gridLines.appendVertex(vTop);
            m_gridLines.appendVertex(vBot);
        }

        for (u16 i = 1; i < m_height; i++)
        {
            Vertex vLeft;
            vLeft.position = glm::vec2{ 0.f, i * m_tileSize };
            vLeft.colour = colour;

            Vertex vRight;
            vRight.position = glm::vec2{ m_width * m_tileSize, i * m_tileSize };
            vRight.colour = colour;

            m_gridLines.appendVertex(vLeft);
            m_gridLines.appendVertex(vRight);
        }
    }

    void Map::addTile(std::vector<Vertex> vertices)
    {
        m_tilesVA.appendArray(vertices);
    }

    void Map::setTileColour(const u64 index, const Colour colour)
    {
        for (u8 i = 0; i < k_maxVerticesPerTile; i++)
        {
            m_tilesVA[index * k_maxVerticesPerTile + i].colour = colour;
        }
    }

    void Map::setGridLineColour(const Colour colour)
    {
        plotGridLines(colour);
    }

    void Map::showGridLines(bool show)
    {
        m_showGridLines = show;
    }

    void Map::createTile(const glm::ivec2& pos, const Colour colour)
    {
        std::vector<Vertex> vertices;
        vertices.resize(k_maxVerticesPerTile);

        float x = (pos.x * m_tileSize);
        float y = (pos.y * m_tileSize);

        vertices[0].position = { x, y };
        vertices[1].position = { x, y + m_tileSize };
        vertices[2].position = { x + m_tileSize, y };
        vertices[3].position = { x + m_tileSize, y };
        vertices[4].position = { x, y + m_tileSize };
        vertices[5].position = { x + m_tileSize, y + m_tileSize };

        for (gmbp::u8 i = 0; i < k_maxVerticesPerTile; i++)
        {
            vertices[i].colour = colour;
        }

        m_tilesVA.appendArray(vertices);
    }

    void Map::createTile(const u32 index, const Colour colour)
    {
        std::vector<gmbp::Vertex> vertices;
        vertices.resize(6);

        float x = (index % m_width) * m_tileSize;
        float y = (index / m_width) * m_tileSize;
    
        vertices[0].position = { x, y };
        vertices[1].position = { x, y + m_tileSize };
        vertices[2].position = { x + m_tileSize, y };
        vertices[3].position = { x + m_tileSize, y };
        vertices[4].position = { x, y + m_tileSize };
        vertices[5].position = { x + m_tileSize, y + m_tileSize };
    
        for (gmbp::u8 i = 0; i < k_maxVerticesPerTile; i++)
        {
            vertices[i].colour = colour;
        }

        m_tilesVA.appendArray(vertices);
    }

    void Map::destroyTile(const glm::ivec2& pos, const Colour colour)
    {
        u32 index = pos.x + pos.y * m_width;
        setTileColour(index, colour);
    }

    void Map::destroyTile(const u32 index, const Colour colour)
    {
        setTileColour(index, colour);
    }
}
#include "gmbp/Map.hpp"

namespace gmbp
{
    Map::Map(u64 width, u64 height, u8 tileSize, Colour defaultColour) :
        m_width(width),
        m_height(height),
        m_tileSize(tileSize),
        m_defaultColour(defaultColour)
    {
        buildMap();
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
                glm::vec2 pos{ (f32)x, (f32)y };

                m_tilesVA.appendArray(createTile(pos, m_defaultColour, (f32)m_tileSize, (f32)m_tileSize));
            }
        }
    }

    void Map::clearMap(Colour clearColour)
    {
        for (u64 i = 0; i < m_tilesVA.length(); i++)
        {
            m_tilesVA[i].colour = clearColour;
        }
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

        m_gridLines.bind();
        m_gridLines.updateBuffer();
    }

    void Map::setTileColour(u64 index, Colour colour)
    {
        for (u8 i = 0; i < k_maxVerticesPerTile; i++)
        {
            m_tilesVA[index * k_maxVerticesPerTile + i].colour = colour;
        }
    }

    void Map::setGridLineColour(Colour colour)
    {
        plotGridLines(colour);
    }

    void Map::showGridLines(bool show)
    {
        m_showGridLines = show;
    }

    std::vector<Vertex> Map::createTile(glm::vec2 pos, Colour defaultColor, f32 width, f32 height)
    {
        std::vector<Vertex> vertices;
        vertices.resize(k_maxVerticesPerTile);

        float x = (pos.x * width);
        float y = (pos.y * height);

        vertices[0].position = { x, y };
        vertices[1].position = { x, y + height };
        vertices[2].position = { x + width, y };
        vertices[3].position = { x + width, y };
        vertices[4].position = { x, y + height };
        vertices[5].position = { x + width, y + height };

        vertices[0].colour = defaultColor;
        vertices[1].colour = defaultColor;
        vertices[2].colour = defaultColor;
        vertices[3].colour = defaultColor;
        vertices[4].colour = defaultColor;
        vertices[5].colour = defaultColor;

        return vertices;
    }
}
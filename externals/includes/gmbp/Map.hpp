#pragma once

#include <glad/glad.h>

#include "Typedefs.hpp"
#include "Colour.hpp"
#include "Shader.hpp"
#include "VertexArray.hpp"
#include "gmbp/Vertex.hpp"

namespace gmbp
{
    class Map
    {
    public:
        Map(u64 width, u64 height, u8 tileSize, Colour defaultColour);

        void draw(Shader shader);
        void buildMap();
        void clearMap(Colour clearColour);
        void clearMap();

        void addTile(std::vector<Vertex> vertices);
        void setTileColour(u64 index, Colour colour);
        void setGridLineColour(Colour colour);
        void showGridLines(bool show);

        glm::vec2 getSizeInPixels() { return glm::vec2{ f32(m_width * m_tileSize), f32(m_height * m_tileSize) }; }
        glm::vec2 getSizeInTiles()  { return glm::vec2{ (f32)m_width, (f32)m_height }; }
        u8 getTileSize()            { return m_tileSize; }
        
    private:
        VertexArray m_tilesVA{ GL_TRIANGLES, GL_STATIC_DRAW };
        VertexArray m_gridLines{ GL_LINES, GL_STATIC_DRAW };

        u64 m_width = 0;
        u64 m_height = 0;
        u8 m_tileSize = 0;
        Colour m_defaultColour;

        bool m_showGridLines = false;
        const u8 k_maxVerticesPerTile = 6;

    private:
        void plotGridLines(Colour colour);
        std::vector<Vertex> createTile(glm::vec2 pos);
    };
}
#pragma once

#include <glad/glad.h>

#include "Typedefs.hpp"
#include "Colour.hpp"
#include "Shader.hpp"
#include "VertexArray.hpp"
#include "Vertex.hpp"

namespace gmbp
{
    class Map
    {
    public:
        Map(u64 width, u64 height, u8 tileSize, Colour defaultColour);

        void draw(Shader shader);
        void buildMap();
        void clearMap();
        void clearMap(const Colour clearColour);
        
        void createTile(const glm::ivec2& pos, const Colour colour);
        void createTile(const u32 index, const Colour colour);
        void destroyTile(const glm::ivec2& pos, const Colour colour);
        void destroyTile(const u32 index, const Colour colour);
        void addTile(std::vector<Vertex> vertices);

        void setTileColour(const u64 index, const Colour colour);
        void setGridLineColour(const Colour colour);
        void showGridLines(bool show);

        const glm::ivec2 getSizeInPixels() const { return glm::vec2{ m_width * m_tileSize, m_height * m_tileSize }; }
        const glm::ivec2 getSizeInTiles() const  { return glm::vec2{ m_width, m_height }; }
        const u8 getTileSize() const { return m_tileSize; }
        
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
    };
}
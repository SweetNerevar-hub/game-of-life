#pragma once

#include <glm/glm.hpp>

#include "Colour.hpp"

namespace gmbp
{
    struct Vertex
    {
        glm::vec2 position;
        Colour colour;
    };
}
#pragma once

#include <array>
#include <string>

#include "raylib.h"

namespace ui
{
    using PieceTextures = std::array<std::array<Texture2D, 6>, 2>;
    const std::string pieces_order = "kqrbnp";

    PieceTextures LoadPieces(const char *folder);
    void UnloadPieces(PieceTextures &textures);
};
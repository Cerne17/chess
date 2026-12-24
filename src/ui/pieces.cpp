#include <string>
#include "pieces.hpp"

namespace ui
{
    PieceTextures LoadPieces(const char *folder)
    {
        const char *sides[] = {"light", "dark"};
        const char *pieces[] = {"king", "queen", "rook", "bishop", "knight", "pawn"};

        PieceTextures piece_textures{};
        for (int side = 0; side < 2; ++side)
        {
            for (int piece = 0; piece < 6; ++piece)
            {
                Texture2D &texture = piece_textures[side][piece];
                texture = LoadTexture(TextFormat("%s/%s/png/%s_%s.png", ASSETS_DIR, folder, sides[side], pieces[piece]));
                GenTextureMipmaps(&texture);
                SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
            }
        }
        return piece_textures;
    }

    void UnloadPieces(PieceTextures &textures)
    {
        for (auto &side_textures : textures)
        {
            for (Texture2D &texture : side_textures)
            {
                UnloadTexture(texture);
            }
        }
    }
} // namespace ui
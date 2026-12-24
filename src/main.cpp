#include <array>
#include <string>
#include <cctype>

#include "chess/board.hpp"
#include "raylib.h"
#include "ui/theme.hpp"
#include "ui/pieces.hpp"

void DrawBoard(Vector2 origin, float squareSize, Color light, Color dark)
{
  const int kBoardSize = 8;

  for (int row = 0; row < kBoardSize; ++row)
  {
    for (int col = 0; col < kBoardSize; ++col)
    {
      Color color = (row + col) % 2 == 0 ? light : dark;
      const Vector2 position{origin.x + col * squareSize,
                             origin.y + row * squareSize};
      DrawRectangleV(position, Vector2{squareSize, squareSize}, color);
    }
  }
}

int main()
{
  constexpr int kWIDTH = 800;
  constexpr int kHEIGHT = 800;
  constexpr float kSIZE = kWIDTH / 8.0f;
  constexpr float kSPEED = 300.0f;

  ui::Theme theme = ui::kCircuit;

  InitWindow(kWIDTH, kHEIGHT, "Sprites");
  SetTargetFPS(60);

  ui::PieceTextures piece_textures = ui::LoadPieces(theme.folder);

  bool selected = false;

  chess::Board board;

  while (!WindowShouldClose())
  {
    const float step = kSPEED * GetFrameTime();

    const Vector2 mouse = GetMousePosition();

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawBoard(Vector2{0, 0}, kSIZE, theme.lightSquare, theme.darkSquare);

    for (int row = 0; row < 8; ++row)
    {
      for (int col = 0; col < 8; ++col)
      {
        char piece = board.at(row, col);
        if (piece == '.')
          continue;
        int side = isupper(piece) ? 0 : 1;
        int position = ui::pieces_order.find(std::tolower(piece));
        Texture2D &texture = piece_textures[side][position];
        DrawTexturePro(texture, Rectangle{0, 0, (float)texture.width, (float)texture.height},
                       Rectangle{col * kSIZE, row * kSIZE, kSIZE, kSIZE},
                       Vector2{0, 0}, 0.0f, RAYWHITE);
      }
    }

    DrawText(
        TextFormat("mouse: %.0f, %.0f", mouse.x, mouse.y), 10, 10, 20, RAYWHITE);
    EndDrawing();
  }
  ui::UnloadPieces(piece_textures);
  CloseWindow();
  return 0;
}

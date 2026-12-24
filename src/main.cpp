#include "board.hpp"
#include "config.hpp"
#include "raylib.h"

#include <array>
#include <string>
#include <cctype>
#include "ui/theme.hpp"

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

  std::array<std::string, 8> board_data = {
      "rnbqkbnr",
      "pppppppp",
      "........",
      "........",
      "........",
      "........",
      "PPPPPPPP",
      "RNBQKBNR"};

  ui::Theme theme = ui::kCircuit;

  InitWindow(kWIDTH, kHEIGHT, "Sprites");
  SetTargetFPS(60);

  const char *sides[] = {"light", "dark"};
  const char *pieces[] = {"king", "queen", "rook", "bishop", "knight", "pawn"};
  const std::string order = "kqrbnp";

  std::array<std::array<Texture2D, 6>, 2> piece_textures{};
  for (int side = 0; side < 2; ++side)
  {
    for (int piece = 0; piece < 6; ++piece)
    {
      Texture2D &texture = piece_textures[side][piece];
      texture = LoadTexture(TextFormat("%s/circuit/png/%s_%s.png", ASSETS_DIR, sides[side], pieces[piece]));
      GenTextureMipmaps(&texture);
      SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
    }
  }

  bool selected = false;

  while (!WindowShouldClose())
  {
    const float step = kSPEED * GetFrameTime();

    const Vector2 mouse = GetMousePosition();

    BeginDrawing();
    ClearBackground(config::Circuit::background);
    DrawBoard(Vector2{0, 0}, kSIZE, theme.lightSquare, theme.darkSquare);

    for (int row = 0; row < 8; ++row)
    {
      for (int col = 0; col < 8; ++col)
      {
        char piece = board_data[row][col];
        if (piece == '.')
          continue;
        int side = isupper(piece) ? 0 : 1;
        int position = order.find(std::tolower(piece));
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

  for (auto &side_textures : piece_textures)
  {
    for (Texture2D &texture : side_textures)
    {
      UnloadTexture(texture);
    }
  }
  CloseWindow();
  return 0;
}

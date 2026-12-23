#include "board.hpp"
#include "config.hpp"
#include "raylib.h"
#include "ui/theme.hpp"

int main()
{
  constexpr int kWIDTH = 800;
  constexpr int kHEIGHT = 800;
  constexpr float kSIZE = 90.0f;
  constexpr float kSPEED = 300.0f;

  ui::Theme theme = ui::kCircuit;

  InitWindow(kWIDTH, kHEIGHT, "Sprites");
  SetTargetFPS(60);

  Texture2D king = LoadTexture(ASSETS_DIR "/circuit/png/light_king.png");
  if (!IsTextureValid(king)) {
    CloseWindow();
    return 1;
  }
  GenTextureMipmaps(&king);
  SetTextureFilter(king, TEXTURE_FILTER_TRILINEAR);

  const Rectangle source{
    0.0f, 0.0f, static_cast<float>(king.width), static_cast<float>(king.height)
  };
  bool selected = false;

  while (!WindowShouldClose()) {
    const float step = kSPEED * GetFrameTime();

    const Vector2 mouse = GetMousePosition();

    BeginDrawing();
    ClearBackground(config::Circuit::background);
    DrawBoard(Vector2{ 0, 0 }, 90.0f, theme.lightSquare, theme.darkSquare);
    DrawText(
      TextFormat("mouse: %.0f, %.0f", mouse.x, mouse.y), 10, 10, 20, RAYWHITE);
    EndDrawing();
  }

  UnloadTexture(king);
  CloseWindow();
  return 0;
}

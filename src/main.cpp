#include "board.hpp"
#include "config.hpp"
#include "raylib.h"

int main(int argc, char** argv)
{
  constexpr int kWIDTH = 720;
  constexpr int kHEIGHT = 720;
  constexpr float kSIZE = 90.0f;
  constexpr float kSTART = 315.0f;
  constexpr float kSPEED = 300.0f;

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
  Rectangle piece{ kSTART, kSTART, kSIZE, kSIZE };
  bool selected = false;

  while (!WindowShouldClose()) {
    const float step = kSPEED * GetFrameTime();

    if (IsKeyDown(KEY_RIGHT))
      piece.x += step;
    if (IsKeyDown(KEY_LEFT))
      piece.x -= step;
    if (IsKeyDown(KEY_UP))
      piece.y -= step;
    if (IsKeyDown(KEY_DOWN))
      piece.y += step;

    if (IsKeyDown(KEY_R)) {
      piece.x = 315.0f;
      piece.y = 315.0f;
    }

    const Vector2 mouse = GetMousePosition();
    const bool hovered = CheckCollisionPointRec(mouse, piece);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      selected = hovered;

    BeginDrawing();
    ClearBackground(config::Circuit::background);
    DrawBoard(Vector2{ 0, 0 },
              80.0f,
              config::Circuit::light_board,
              config::Circuit::dark_board);
    if (selected)
      DrawRectangleRec(piece, Fade(YELLOW, 0.45));
    DrawTexturePro(king, source, piece, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    if (hovered)
      DrawRectangleLinesEx(piece, 4.0f, BLACK);
    DrawText(
      TextFormat("mouse: %.0f, %.0f", mouse.x, mouse.y), 10, 10, 20, RAYWHITE);
    EndDrawing();
  }

  UnloadTexture(king);
  CloseWindow();
  return 0;
}

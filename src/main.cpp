#include "raylib.h"

int main(int argc, char** argv)
{
  constexpr int kWIDTH = 720;
  constexpr int kHEIGHT = 720;
  constexpr float kSIZE = 90.0f;
  constexpr float kSPEED = 300.0f;

  InitWindow(kWIDTH, kHEIGHT, "Fundamentals");
  SetTargetFPS(60);

  Rectangle square{ 315.0f, 315.0f, kSIZE, kSIZE };
  bool selected = false;

  while (!WindowShouldClose()) {
    const float step = kSPEED * GetFrameTime();
    if (IsKeyDown(KEY_RIGHT))
      square.x += step;
    if (IsKeyDown(KEY_LEFT))
      square.x -= step;
    if (IsKeyDown(KEY_UP))
      square.y -= step;
    if (IsKeyDown(KEY_DOWN))
      square.y += step;

    if (IsKeyDown(KEY_R)) {
      square.x = 315.0f;
      square.y = 315.0f;
    }

    const Vector2 mouse = GetMousePosition();
    const bool hovered = CheckCollisionPointRec(mouse, square);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      selected = hovered;

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawRectangleRec(square, selected ? ORANGE : DARKGREEN);
    if (hovered)
      DrawRectangleLinesEx(square, 4.0f, BLACK);
    DrawText(
      TextFormat("mouse: %.0f, %.0f", mouse.x, mouse.y), 10, 10, 20, DARKGRAY);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}

#include "board.hpp"
#include "raylib.h"

void DrawBoard(Vector2 origin, float squareSize, Color light, Color dark)
{
  const int kBoardSize = 8;

  for (int row = 0; row < kBoardSize; ++row) {
    for (int col = 0; col < kBoardSize; ++col) {
      Color color = (row + col) % 2 == 0 ? light : dark;
      const Vector2 position{ origin.x + col * squareSize,
                              origin.y + row * squareSize };
      DrawRectangleV(position, Vector2{ squareSize, squareSize }, color);
    }
  }
}

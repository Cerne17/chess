#include "board.hpp"
#include "raylib.h"

void DrawBoard(const int kWIDTH,
               const int kHEIGHT,
               const float kSQUARESIZE,
               Color WhiteColor,
               Color DarkColor)
{
  const int h_square_amount = kWIDTH / kSQUARESIZE;
  const int v_square_amount = kHEIGHT / kSQUARESIZE;
  for (int row = 0; row < v_square_amount; ++row) {
    for (int col = 0; col < h_square_amount; ++col) {
      const Color color = (row + col) % 2 == 0 ? WhiteColor : DarkColor;
      DrawRectangle(
        col * kSQUARESIZE, row * kSQUARESIZE, kSQUARESIZE, kSQUARESIZE, color);
    }
  }
}

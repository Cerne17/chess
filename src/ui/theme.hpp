#pragma once

#include "raylib.h"

namespace ui {
struct Theme
{
  const char* folder; // subfolder of assets
  Color lightSquare;
  Color darkSquare;
};

inline constexpr Theme kCircuit{
  "circuit",
  Color{ 0xd9, 0xd4, 0xbd, 255 },
  Color{ 0x4f, 0x7a, 0x63, 255 },
};
} // namespace ui

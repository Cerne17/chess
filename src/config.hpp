#pragma once

#include "raylib.h"

namespace config {
struct Circuit
{
  static inline const Color light = GetColor(0xf3e7c9ff);
  static inline const Color light_outline = GetColor(0x2b1c12ff);
  static inline const Color light_accent = GetColor(0xb85f24ff);
  static inline const Color light_board = GetColor(0xd9d4bdff);

  static inline const Color dark = GetColor(0x202652ff);
  static inline const Color dark_outline = GetColor(0xdff7f4ff);
  static inline const Color dark_accent = GetColor(0x4fd8cfff);
  static inline const Color dark_board = GetColor(0x4f7a63ff);

  static inline const Color background = GetColor(0xf4efe2ff);
  static inline const Color text = GetColor(0x1d2521ff);
};
} // namespace config

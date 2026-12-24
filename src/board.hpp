#pragma once

#include "chess/types.hpp"
#include "raylib.h"
#include "ui/theme.hpp"
#include <array>

namespace chess
{
  class Board
  {
  private:
    std::array<Piece *, 64> _board_status;

  public:
    Board();
    Board(const ui::Theme theme);
    ~Board();
  };
} // namespace chess

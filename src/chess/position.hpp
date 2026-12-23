#pragma once

#include <array>

class Position
{
private:
  std::array<std::optional<Piece>, 64> squares_{};

public:
  static Position starting();
  std::optional<Piece> at(int row, int col) const;
};

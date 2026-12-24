#pragma once
#include <utility> // for pairs
#include <vector>

namespace chess {

enum class Side
{
  LIGHT,
  DARK
};

class Piece
{
private:
  Side side;
  std::pair<int, int> _position;

public:
  Piece(std::pair<int, int> initial_position)
    : _position(initial_position) {};
  Piece(int row, int col)
    : _position(std::pair<int, int>(row, col)) {};
  ~Piece();

  std::vector<std::pair<int, int>> available_moves();
};

class Pawn : public Piece
{
private:
  bool _didMove = false;
  bool _lastMoveLong = false;
};

class Knight : public Piece
{};

class Bishop : public Piece
{};

class Rook : public Piece
{
private:
  bool _didMove = false;
};

class Queen : public Piece
{};

class King : public Piece
{
private:
  bool _didMove = false;
};
} // namespace chess

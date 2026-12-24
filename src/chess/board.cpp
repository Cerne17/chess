#include "board.hpp"

char chess::Board::at(int row, int col) const
{
    if (row < 0 || row >= 8 || col < 0 || col >= 8)
    {
        return '\0'; // Return null char for out-of-bounds access
    }
    return positions[row][col];
}
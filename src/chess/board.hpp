#pragma once

#include <array>
#include <string>

namespace chess
{
    struct Board
    {
        std::array<std::string, 8> positions = {
            "rnbqkbnr",
            "pppppppp",
            "........",
            "........",
            "........",
            "........",
            "PPPPPPPP",
            "RNBQKBNR"};

        char at(int row, int col) const;
    };
} // namespace chess
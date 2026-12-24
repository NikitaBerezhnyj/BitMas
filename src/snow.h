#pragma once

#include "screen.h"

#include <vector>

class Snow
{
public:
    Snow(int rows, int cols, int maxRows);

    void fall();
    void draw(Screen &screen) const;

private:
    struct Flake
    {
        int row;
        int col;
    };

    void settle(int col);

    int rows;
    // Depth and its limit are counted in eighths of a row.
    std::vector<int> depth;
    std::vector<int> limit;
    std::vector<Flake> flakes;
};

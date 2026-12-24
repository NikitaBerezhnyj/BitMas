#include "snow.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
    // UTF-8 bytes of the lower block elements, from one eighth to a full cell.
    const char *const blocks[] = {"\xE2\x96\x81", "\xE2\x96\x82", "\xE2\x96\x83", "\xE2\x96\x84",
                                  "\xE2\x96\x85", "\xE2\x96\x86", "\xE2\x96\x87", "\xE2\x96\x88"};
}

Snow::Snow(int rows, int cols, int maxRows) : rows(rows), depth(cols, 0), limit(cols)
{
    double phase = std::rand() % 100;
    for (int col = 0; col < cols; ++col)
    {
        double hill = 0.6 * std::sin(col / 7.0 + phase) + 0.4 * std::sin(col / 3.0);
        limit[col] = static_cast<int>(maxRows * 8 * (0.7 + 0.3 * hill));
    }
}

void Snow::fall()
{
    int cols = static_cast<int>(depth.size());
    std::vector<Flake> falling;
    for (Flake flake : flakes)
    {
        ++flake.row;
        if (std::rand() % 4 == 0)
            flake.col = (flake.col + (std::rand() % 2 ? 1 : cols - 1)) % cols;
        if (flake.row < rows - 1 - depth[flake.col] / 8)
            falling.push_back(flake);
        else
            settle(flake.col);
    }
    for (int i = 0; i < std::max(cols / 40, 1); ++i)
        falling.push_back({0, std::rand() % cols});
    flakes.swap(falling);
}

void Snow::draw(Screen &screen) const
{
    for (const Flake &flake : flakes)
        if (screen[flake.row][flake.col].symbol == " ")
            put(screen, flake.row, flake.col, ".", white);
    for (int col = 0; col < static_cast<int>(depth.size()); ++col)
        for (int rest = depth[col], row = rows - 1; rest > 0; rest -= 8, --row)
            put(screen, row, col, blocks[std::min(rest, 8) - 1], white);
}

// Snow slides into a noticeably lower neighbor, which keeps the drifts smooth.
void Snow::settle(int col)
{
    int cols = static_cast<int>(depth.size());
    for (int next : {col - 1, col + 1})
        if (next >= 0 && next < cols && depth[next] + 2 < depth[col])
            col = next;
    depth[col] = std::max(depth[col], std::min(depth[col] + 2, limit[col]));
}

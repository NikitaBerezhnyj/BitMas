#include "screen.h"

#include <iostream>

const char *const green = "\033[0;32m";
const char *const red = "\033[0;31m";
const char *const yellow = "\033[0;33m";
const char *const blue = "\033[0;34m";
const char *const white = "\033[0;97m";
const char *const reset = "\033[0m";

Screen blankScreen(int rows, int cols)
{
    return Screen(rows, std::vector<Cell>(cols, {" ", reset}));
}

void put(Screen &screen, int row, int col, const std::string &symbol, const char *color)
{
    if (row >= 0 && row < static_cast<int>(screen.size()) && col >= 0 && col < static_cast<int>(screen[row].size()))
        screen[row][col] = {symbol, color};
}

void show(const Screen &screen)
{
    std::string frame;
    const char *color = nullptr;
    for (std::size_t row = 0; row < screen.size(); ++row)
    {
        frame += "\033[" + std::to_string(row + 1) + ";1H";
        for (const Cell &cell : screen[row])
        {
            if (cell.color != color)
                frame += color = cell.color;
            frame += cell.symbol;
        }
    }
    std::cout << frame << std::flush;
}

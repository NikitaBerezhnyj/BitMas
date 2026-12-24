#pragma once

#include <string>
#include <vector>

extern const char *const green;
extern const char *const red;
extern const char *const yellow;
extern const char *const blue;
extern const char *const white;
extern const char *const reset;

struct Cell
{
    std::string symbol;
    const char *color;
};

using Screen = std::vector<std::vector<Cell>>;

Screen blankScreen(int rows, int cols);
void put(Screen &screen, int row, int col, const std::string &symbol, const char *color);
void show(const Screen &screen);

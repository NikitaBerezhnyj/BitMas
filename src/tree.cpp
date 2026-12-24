#include "tree.h"

#include <cstdlib>

namespace
{
    const char *randomColor()
    {
        const char *const colors[] = {green, red, yellow, blue};
        return colors[std::rand() % 4];
    }
}

void drawTree(Screen &screen, int height, bool holiday, int year)
{
    int cols = static_cast<int>(screen[0].size());
    int left = (cols - (2 * height - 1)) / 2;

    for (int row = 0; row < height; ++row)
    {
        for (int i = 0; i < 2 * row + 1; ++i)
        {
            bool ornament = holiday && std::rand() % 5 == 0;
            put(screen, height + row, left + height - 1 - row + i, ornament ? "0" : "*", ornament ? randomColor() : green);
        }
    }
    put(screen, 2 * height, left + height - 1, "*", red);

    if (holiday)
    {
        std::string text = "Happy new " + std::to_string(year) + " year!";
        int start = (cols - static_cast<int>(text.size())) / 2;
        for (int i = 0; i < static_cast<int>(text.size()); ++i)
            put(screen, 2 * height + 2, start + i, std::string(1, text[i]), randomColor());
    }
}

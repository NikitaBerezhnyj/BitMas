#include "screen.h"
#include "snow.h"
#include "terminal.h"
#include "tree.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <thread>

namespace
{
    std::atomic<bool> running(true);

    void stop(int)
    {
        running = false;
    }
}

int main()
{
    std::signal(SIGINT, stop);
    Terminal terminal;

    int rows, cols;
    terminal.size(rows, cols);
    int height = std::max(rows / 3, 1);
    height = std::min(height, (cols + 1) / 2);

    std::time_t now = std::time(nullptr);
    std::tm date = *std::localtime(&now);
    bool december = date.tm_mon == 11;
    bool holiday = december || date.tm_mon == 0;
    int year = 1900 + date.tm_year + (december ? 1 : 0);
    std::srand(static_cast<unsigned>(now));

    int belowText = std::max(rows - (2 * height + 3), 0);
    Snow snow(rows, cols, std::min(std::max(rows / 8, 1), belowText));
    Screen scene;

    for (int tick = 0; running; ++tick)
    {
        if (tick % 7 == 0)
        {
            scene = blankScreen(rows, cols);
            drawTree(scene, height, holiday, year);
        }
        Screen screen = scene;
        if (holiday)
        {
            snow.fall();
            snow.draw(screen);
        }
        show(screen);
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

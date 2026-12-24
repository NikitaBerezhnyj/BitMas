#include <algorithm>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

const char *const green = "\033[0;32m";
const char *const red = "\033[0;31m";
const char *const white = "\033[0;97m";
const char *const reset = "\033[0m";
const char *const colors[] = {green, red, "\033[0;33m", "\033[0;34m"};

std::atomic<bool> running(true);

void stop(int)
{
    running = false;
}

void setupTerminal()
{
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

void getTerminalSize(int &rows, int &cols)
{
    rows = 24;
    cols = 80;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
    {
        rows = info.srWindow.Bottom - info.srWindow.Top + 1;
        cols = info.srWindow.Right - info.srWindow.Left + 1;
    }
#else
    winsize size;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_row > 0 && size.ws_col > 0)
    {
        rows = size.ws_row;
        cols = size.ws_col;
    }
#endif
}

const char *randomColor()
{
    return colors[std::rand() % 4];
}

struct Cell
{
    char symbol;
    const char *color;
};

using Screen = std::vector<std::vector<Cell>>;

void put(Screen &screen, int row, int col, char symbol, const char *color)
{
    if (row >= 0 && row < static_cast<int>(screen.size()) && col >= 0 && col < static_cast<int>(screen[row].size()))
        screen[row][col] = {symbol, color};
}

Screen drawScene(int rows, int cols, int height, bool holiday, int year)
{
    Screen screen(rows, std::vector<Cell>(cols, {' ', reset}));
    int left = (cols - (2 * height - 1)) / 2;

    for (int row = 0; row < height; ++row)
    {
        for (int i = 0; i < 2 * row + 1; ++i)
        {
            bool ornament = holiday && std::rand() % 5 == 0;
            put(screen, height + row, left + height - 1 - row + i, ornament ? '0' : '*', ornament ? randomColor() : green);
        }
    }
    put(screen, 2 * height, left + height - 1, '*', red);

    if (holiday)
    {
        std::string text = "Happy new " + std::to_string(year) + " year!";
        int start = (cols - static_cast<int>(text.size())) / 2;
        for (int i = 0; i < static_cast<int>(text.size()); ++i)
            put(screen, 2 * height + 2, start + i, text[i], randomColor());
    }
    return screen;
}

struct Flake
{
    int row;
    int col;
};

class Snow
{
public:
    Snow(int rows, int cols, int maxDepth) : rows(rows), maxDepth(maxDepth), depth(cols, 0) {}

    void fall()
    {
        int cols = static_cast<int>(depth.size());
        std::vector<Flake> falling;
        for (Flake flake : flakes)
        {
            ++flake.row;
            if (std::rand() % 4 == 0)
                flake.col = (flake.col + (std::rand() % 2 ? 1 : cols - 1)) % cols;
            if (flake.row < rows - 1 - depth[flake.col])
                falling.push_back(flake);
            else if (depth[flake.col] < maxDepth)
                ++depth[flake.col];
        }
        for (int i = 0; i < std::max(cols / 40, 1); ++i)
            falling.push_back({0, std::rand() % cols});
        flakes.swap(falling);
    }

    void draw(Screen &screen) const
    {
        for (const Flake &flake : flakes)
            if (screen[flake.row][flake.col].symbol == ' ')
                put(screen, flake.row, flake.col, '.', white);
        for (int col = 0; col < static_cast<int>(depth.size()); ++col)
            for (int level = 0; level < depth[col]; ++level)
                put(screen, rows - 1 - level, col, '#', white);
    }

private:
    int rows;
    int maxDepth;
    std::vector<int> depth;
    std::vector<Flake> flakes;
};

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

int main()
{
    std::signal(SIGINT, stop);
    setupTerminal();

    int rows, cols;
    getTerminalSize(rows, cols);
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

    std::cout << "\033[?25l\033[2J";
    for (int tick = 0; running; ++tick)
    {
        if (tick % 7 == 0)
            scene = drawScene(rows, cols, height, holiday, year);
        Screen screen = scene;
        if (holiday)
        {
            snow.fall();
            snow.draw(screen);
        }
        show(screen);
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
    std::cout << reset << "\033[?25h\n";
}

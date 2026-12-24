#include <algorithm>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>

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

std::string indent(int count)
{
    return std::string(std::max(count, 0), ' ');
}

std::string drawFrame(int height, int width, bool holiday, int year)
{
    std::string frame(height, '\n');
    int left = (width - (2 * height - 1)) / 2;

    for (int row = 1; row <= height; ++row)
    {
        frame += indent(left + height - row);
        for (int i = 0; i < 2 * row - 1; ++i)
        {
            if (holiday && std::rand() % 5 == 0)
                frame += std::string(randomColor()) + "0";
            else
                frame += std::string(green) + "*";
        }
        frame += '\n';
    }
    frame += indent(left + height - 1) + red + "*\n\n";

    if (holiday)
    {
        std::string text = "Happy new " + std::to_string(year) + " year!";
        frame += indent((width - static_cast<int>(text.size())) / 2);
        for (char c : text)
            frame += std::string(randomColor()) + c;
    }
    return frame + reset;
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

    std::cout << "\033[?25l\033[2J";
    while (running)
    {
        std::cout << "\033[H" << drawFrame(height, cols, holiday, year) << std::flush;
        for (int tick = 0; tick < 10 && running; ++tick)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << reset << "\033[?25h\n";
}

#include "terminal.h"
#include "screen.h"

#include <iostream>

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

Terminal::Terminal()
{
#ifdef _WIN32
    codePage = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    std::cout << "\033[?25l\033[2J";
}

Terminal::~Terminal()
{
    std::cout << reset << "\033[?25h\n"
              << std::flush;
#ifdef _WIN32
    SetConsoleOutputCP(codePage);
#endif
}

void Terminal::size(int &rows, int &cols) const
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
    winsize window;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &window) == 0 && window.ws_row > 0 && window.ws_col > 0)
    {
        rows = window.ws_row;
        cols = window.ws_col;
    }
#endif
}

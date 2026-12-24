# BitMas

<p align='center'>
    <img src="assets/screenshot.png" alt="working screen" style="width:70%">
</p>

An animated Christmas tree that lives in your terminal.

## Overview

BitMas is a small C++ program that draws a Christmas tree out of text characters. In December and January the ornaments blink in random colors above a New Year greeting. For the rest of the year the tree stands plain and green, waiting for the season.

## Features

- Blinking ornaments that change place and color every second.
- Snow that keeps falling and settles into drifts of limited height, in December and January.
- A multicolored "Happy new year!" greeting with the right year: the upcoming one in December, the current one in January.
- A quiet off-season mode: from February to November you get an undecorated tree.
- The tree is sized and centered to fit the terminal window at launch.

## Technologies Used

- C++11
- CMake 3.10+
- Windows Console API and POSIX `ioctl`
- ANSI escape codes

## Getting Started

BitMas runs natively on Linux, Windows 10 or newer, and macOS.

Ready-made binaries are on the [Releases](https://github.com/NikitaBerezhnyj/BitMas/releases) page. They are not signed, so macOS blocks a downloaded one until you run `xattr -d com.apple.quarantine bitmas`.

On Debian, Ubuntu and Mint you can download the `.deb` package and install it, then run `bitmas` from any folder:

```bash
sudo apt install ./bitmas_*_amd64.deb
```

To build it yourself, you need a C++11 compiler: g++, Clang, MinGW-w64 or Visual Studio.

To get started with BitMas, follow these steps:

1. Clone the repository:

   ```bash
   git clone https://github.com/NikitaBerezhnyj/BitMas.git
   cd BitMas
   ```

2. Build it with CMake:

   ```bash
   cmake -S . -B build
   cmake --build build
   ```

   On Windows with MinGW-w64, replace the first command with:

   ```bash
   cmake -S . -B build -G "MinGW Makefiles"
   ```

   Or compile it directly with g++ on Linux:

   ```bash
   mkdir build
   g++ -std=c++11 src/*.cpp -o build/bitmas
   ```

   With MinGW-w64 on Windows:

   ```bash
   mkdir build
   g++ -std=c++11 src/*.cpp -o build/bitmas.exe -static
   ```

## Usage

Once the project is built, you can:

1. Run it. After a CMake build:

   ```bash
   ./build/bitmas
   ```

   In the Windows Command Prompt:

   ```
   .\build\bitmas.exe
   ```

2. Watch the tree. If you resize the window, restart the program so the tree fits again.
3. Press `Ctrl+C` to exit.

## License & Community Guidelines

- [License](LICENSE) — project license.
- [Code of Conduct](CODE_OF_CONDUCT.md) — expected behavior for contributors.
- [Contributing Guide](CONTRIBUTING.md) — how to help the project.
- [Security Policy](SECURITY.md) — reporting security issues.

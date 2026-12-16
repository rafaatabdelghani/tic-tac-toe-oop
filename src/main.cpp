#include <cstdlib>
#include <exception>
#include <iostream>
#include <string_view>

#include "Console.hpp"
#include "Game.hpp"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace {
/// Windows console setup: UTF-8 output (for the box-drawing board) and ANSI
/// escape processing (for colors). Falls back to plain text if unsupported.
void prepareWindowsConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out == INVALID_HANDLE_VALUE || !GetConsoleMode(out, &mode) ||
        !SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        ttt::console::setColorEnabled(false);
    }
}
}  // namespace
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    prepareWindowsConsole();
#endif
    // Honour https://no-color.org and an explicit flag.
    if (std::getenv("NO_COLOR") != nullptr) {
        ttt::console::setColorEnabled(false);
    }
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--no-color") {
            ttt::console::setColorEnabled(false);
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: tictactoe [--no-color]\n";
            return EXIT_SUCCESS;
        }
    }

    try {
        ttt::Game game(std::cin, std::cout);
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "ComputerPlayer.h"
#include "Game.h"
#include "HumanPlayer.h"
#include "Strategies.h"

namespace {

int askNumber(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::cout << prompt;
        int n;
        if (std::cin >> n && n >= lo && n <= hi) return n;
        if (std::cin.eof()) throw std::runtime_error("Input ended");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}

std::unique_ptr<Strategy> makeStrategy(int level) {
    switch (level) {
        case 1: return std::make_unique<RandomStrategy>();
        case 2: return std::make_unique<MediumStrategy>();
        default: return std::make_unique<MinimaxStrategy>();
    }
}

}  // namespace

int main() {
    try {
        std::cout << "===== Tic-Tac-Toe (X-O) =====\n\n"
                  << "Game mode:\n  1) Player vs Player\n  2) Player vs Computer\n";
        int mode = askNumber("Choose: ", 1, 2);

        std::unique_ptr<Player> first, second;

        if (mode == 1) {
            first = std::make_unique<HumanPlayer>("Player 1", 'X');
            second = std::make_unique<HumanPlayer>("Player 2", 'O');
        } else {
            std::cout << "\nDifficulty:\n  1) Easy\n  2) Medium\n  3) Hard\n";
            int level = askNumber("Choose: ", 1, 3);

            std::cout << "\nPlay as:\n  1) X\n  2) O\n";
            char humanSymbol = askNumber("Choose: ", 1, 2) == 1 ? 'X' : 'O';
            char cpuSymbol = opponentOf(humanSymbol);

            std::cout << "\nWho moves first?\n  1) You\n  2) Computer\n";
            bool humanFirst = askNumber("Choose: ", 1, 2) == 1;

            auto human = std::make_unique<HumanPlayer>("You", humanSymbol);
            auto cpu = std::make_unique<ComputerPlayer>(cpuSymbol, makeStrategy(level));
            std::cout << "Computer difficulty: " << cpu->strategyName() << '\n';

            if (humanFirst) {
                first = std::move(human);
                second = std::move(cpu);
            } else {
                first = std::move(cpu);
                second = std::move(human);
            }
        }

        Game game(std::move(first), std::move(second));

        while (true) {
            game.playRound();
            game.printScore();
            std::cout << "\n  1) New round\n  2) Reset score and play again\n  3) Quit\n";
            int choice = askNumber("Choose: ", 1, 3);
            if (choice == 3) break;
            if (choice == 2) game.resetScore();
        }
        std::cout << "Thanks for playing!\n";
    } catch (const std::exception& e) {
        std::cout << "\nGoodbye (" << e.what() << ")\n";
    }
    return 0;
}

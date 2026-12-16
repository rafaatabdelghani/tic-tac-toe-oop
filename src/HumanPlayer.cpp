#include "HumanPlayer.hpp"

#include <cctype>
#include <istream>
#include <ostream>
#include <vector>

#include "Console.hpp"

namespace ttt {

std::optional<Move> HumanPlayer::parseMove(std::string_view line) {
    // Collect the integer tokens; any other non-separator character is a syntax error.
    std::vector<int> numbers;
    for (std::size_t i = 0; i < line.size();) {
        const auto ch = static_cast<unsigned char>(line[i]);
        if (std::isdigit(ch)) {
            int value = 0;
            while (i < line.size() && std::isdigit(static_cast<unsigned char>(line[i]))) {
                value = value * 10 + (line[i] - '0');
                if (value > 100) {
                    return std::nullopt;  // absurdly large, reject early
                }
                ++i;
            }
            numbers.push_back(value);
        } else if (std::isspace(ch) || ch == ',') {
            ++i;
        } else {
            return std::nullopt;
        }
    }

    if (numbers.size() == 1 && numbers[0] >= 1 && numbers[0] <= Board::kCells) {
        const int index = numbers[0] - 1;
        return Move{index / Board::kSize, index % Board::kSize};
    }
    if (numbers.size() == 2 && numbers[0] >= 1 && numbers[0] <= Board::kSize &&
        numbers[1] >= 1 && numbers[1] <= Board::kSize) {
        return Move{numbers[0] - 1, numbers[1] - 1};
    }
    return std::nullopt;
}

Move HumanPlayer::chooseMove(const Board& board) const {
    while (true) {
        out_ << console::bold(name()) << " (" << console::symbol(symbol())
             << ") - enter row col (1-3), cell 1-9, or q: " << std::flush;

        std::string line;
        if (!std::getline(in_, line)) {
            throw InputClosed{};
        }

        // Trim for the quit check.
        const auto first = line.find_first_not_of(" \t\r");
        const std::string_view trimmed =
            first == std::string::npos ? std::string_view{} : std::string_view(line).substr(first);
        if (!trimmed.empty() && (trimmed[0] == 'q' || trimmed[0] == 'Q') &&
            trimmed.find_first_not_of(" \t\r", 1) == std::string_view::npos) {
            throw QuitRequested{};
        }

        const auto move = parseMove(line);
        if (!move) {
            out_ << console::error("  Invalid input. Example: \"2 3\" or \"5\".") << '\n';
            continue;
        }
        if (!board.isValidMove(*move)) {
            out_ << console::error("  That cell is already taken. Pick an empty one.") << '\n';
            continue;
        }
        return *move;
    }
}

}  // namespace ttt

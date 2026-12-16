#pragma once
// Core value types and scoped enumerations shared by every module.

#include <cstdint>
#include <stdexcept>
#include <string_view>

namespace ttt {

/// State of a single square on the board.
enum class Cell : std::uint8_t { Empty, X, O };

/// A player's mark. Deliberately distinct from Cell: a Symbol can never be "Empty".
enum class Symbol : std::uint8_t { X, O };

enum class GameMode : std::uint8_t { PlayerVsPlayer, PlayerVsComputer };

enum class Difficulty : std::uint8_t { Easy, Medium, Hard };

enum class GameStatus : std::uint8_t { InProgress, XWins, OWins, Draw };

/// Zero-based board coordinate.
struct Move {
    int row{0};
    int col{0};

    friend constexpr bool operator==(const Move&, const Move&) = default;
};

// ---- Free helper functions (constexpr, header-only) ------------------------

[[nodiscard]] constexpr Cell toCell(Symbol s) noexcept {
    return s == Symbol::X ? Cell::X : Cell::O;
}

[[nodiscard]] constexpr Symbol opponent(Symbol s) noexcept {
    return s == Symbol::X ? Symbol::O : Symbol::X;
}

[[nodiscard]] constexpr char toChar(Symbol s) noexcept {
    return s == Symbol::X ? 'X' : 'O';
}

[[nodiscard]] constexpr char toChar(Cell c) noexcept {
    switch (c) {
        case Cell::X: return 'X';
        case Cell::O: return 'O';
        case Cell::Empty: break;
    }
    return ' ';
}

/// Converts a non-empty cell to its symbol. Throws for Cell::Empty.
[[nodiscard]] constexpr Symbol toSymbol(Cell c) {
    if (c == Cell::Empty) {
        throw std::invalid_argument("toSymbol: cell is empty");
    }
    return c == Cell::X ? Symbol::X : Symbol::O;
}

[[nodiscard]] constexpr GameStatus winStatusFor(Symbol s) noexcept {
    return s == Symbol::X ? GameStatus::XWins : GameStatus::OWins;
}

[[nodiscard]] constexpr std::string_view toString(Difficulty d) noexcept {
    switch (d) {
        case Difficulty::Easy: return "Easy";
        case Difficulty::Medium: return "Medium";
        case Difficulty::Hard: return "Hard";
    }
    return "Unknown";
}

[[nodiscard]] constexpr std::string_view toString(GameMode m) noexcept {
    return m == GameMode::PlayerVsPlayer ? "Player vs Player" : "Player vs Computer";
}

}  // namespace ttt

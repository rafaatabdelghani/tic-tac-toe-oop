#pragma once

#include <iosfwd>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

#include "Player.hpp"

namespace ttt {

/// Thrown when the user types 'q' during a move.
class QuitRequested : public std::runtime_error {
public:
    QuitRequested() : std::runtime_error("player requested to quit") {}
};

/// Thrown when the input stream ends (EOF / closed pipe).
class InputClosed : public std::runtime_error {
public:
    InputClosed() : std::runtime_error("input stream closed") {}
};

/// Reads moves from a stream. Accepted formats (1-based):
///   "row col"   e.g. "2 3"   (also "2,3")
///   "n"         e.g. "5"     cell number 1..9, numbered left-to-right, top-to-bottom
///   "q"         quit
/// Streams are injected so the class is unit-testable with std::istringstream.
class HumanPlayer final : public Player {
public:
    HumanPlayer(Symbol symbol, std::string name, std::istream& in, std::ostream& out)
        : Player(symbol, std::move(name)), in_(in), out_(out) {}

    [[nodiscard]] Move chooseMove(const Board& board) const override;

    /// Pure parsing helper (no board validation). Returns nullopt on bad syntax.
    [[nodiscard]] static std::optional<Move> parseMove(std::string_view line);

private:
    std::istream& in_;
    std::ostream& out_;
};

}  // namespace ttt

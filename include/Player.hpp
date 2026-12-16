#pragma once
// Player: abstract base for anything that can choose a move.

#include <string>
#include <utility>

#include "Board.hpp"
#include "Types.hpp"

namespace ttt {

class Player {
public:
    Player(Symbol symbol, std::string name) : symbol_(symbol), name_(std::move(name)) {}
    virtual ~Player() = default;

    // Polymorphic base owned via unique_ptr: no copying (prevents slicing).
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    Player(Player&&) = delete;
    Player& operator=(Player&&) = delete;

    [[nodiscard]] Symbol symbol() const noexcept { return symbol_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }

    /// Returns a legal move for the current board. Never modifies the board.
    [[nodiscard]] virtual Move chooseMove(const Board& board) const = 0;

    [[nodiscard]] virtual bool isComputer() const noexcept { return false; }

private:
    Symbol symbol_;
    std::string name_;
};

}  // namespace ttt

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"

// Abstract base class. Game talks to every player through this interface,
// so it treats humans and computers the same way (polymorphism).
class Player {
public:
    Player(std::string name, char symbol) : name_(std::move(name)), symbol_(symbol) {}
    virtual ~Player() = default;

    // Returns the chosen cell (0..8). Must be a valid empty cell.
    virtual int chooseMove(const Board& board) = 0;

    char getSymbol() const { return symbol_; }
    const std::string& getName() const { return name_; }

protected:
    std::string name_;
    char symbol_;
};

#endif

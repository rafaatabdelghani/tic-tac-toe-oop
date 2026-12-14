#ifndef HUMAN_PLAYER_H
#define HUMAN_PLAYER_H

#include <iostream>
#include "Player.h"

// Reads the move from an input stream (std::cin by default).
// Taking the streams as parameters makes the class easy to test.
class HumanPlayer : public Player {
public:
    HumanPlayer(std::string name, char symbol,
                std::istream& in = std::cin, std::ostream& out = std::cout);

    int chooseMove(const Board& board) override;

private:
    std::istream& in_;
    std::ostream& out_;
};

#endif

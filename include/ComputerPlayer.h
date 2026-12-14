#ifndef COMPUTER_PLAYER_H
#define COMPUTER_PLAYER_H

#include <memory>
#include "Player.h"
#include "Strategy.h"

// Delegates the decision to a Strategy object (composition).
class ComputerPlayer : public Player {
public:
    ComputerPlayer(char symbol, std::unique_ptr<Strategy> strategy);

    int chooseMove(const Board& board) override;

    // Change difficulty at any time without touching this class's code.
    void setStrategy(std::unique_ptr<Strategy> strategy);
    std::string strategyName() const;

private:
    std::unique_ptr<Strategy> strategy_;
};

#endif

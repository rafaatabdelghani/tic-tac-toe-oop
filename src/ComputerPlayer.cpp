#include "ComputerPlayer.h"

#include <stdexcept>

ComputerPlayer::ComputerPlayer(char symbol, std::unique_ptr<Strategy> strategy)
    : Player("Computer", symbol), strategy_(std::move(strategy)) {
    if (!strategy_) throw std::invalid_argument("Strategy must not be null");
}

int ComputerPlayer::chooseMove(const Board& board) {
    return strategy_->pickMove(board, symbol_);
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> strategy) {
    if (!strategy) throw std::invalid_argument("Strategy must not be null");
    strategy_ = std::move(strategy);
}

std::string ComputerPlayer::strategyName() const { return strategy_->name(); }

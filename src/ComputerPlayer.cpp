#include "ComputerPlayer.hpp"

#include <stdexcept>

namespace ttt {

ComputerPlayer::ComputerPlayer(Symbol symbol, std::unique_ptr<Strategy> strategy, std::string name)
    : Player(symbol, std::move(name)) {
    setStrategy(std::move(strategy));
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("ComputerPlayer::setStrategy: strategy must not be null");
    }
    strategy_ = std::move(strategy);  // previous strategy destroyed here (RAII)
}

Move ComputerPlayer::chooseMove(const Board& board) const {
    return strategy_->selectMove(board, symbol(), opponent(symbol()));
}

}  // namespace ttt

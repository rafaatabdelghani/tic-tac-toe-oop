#include "Game.h"

#include <stdexcept>

Game::Game(std::unique_ptr<Player> first, std::unique_ptr<Player> second, std::ostream& out)
    : out_(out) {
    if (!first || !second) throw std::invalid_argument("Players must not be null");
    if (first->getSymbol() == second->getSymbol())
        throw std::invalid_argument("Players must have different symbols");
    players_[0] = std::move(first);
    players_[1] = std::move(second);
}

char Game::playRound() {
    board_.reset();
    int turn = 0;  // players_[0] always starts the round

    while (!board_.isGameOver()) {
        Player& current = *players_[turn];
        board_.print(out_);
        int move = current.chooseMove(board_);
        if (!board_.placeMark(move, current.getSymbol()))
            throw std::logic_error(current.getName() + " made an invalid move");
        out_ << current.getName() << " (" << current.getSymbol() << ") played "
             << move + 1 << '\n';
        turn = 1 - turn;
    }

    board_.print(out_);
    char w = board_.winner();
    if (w == 'X') {
        ++score_.xWins;
    } else if (w == 'O') {
        ++score_.oWins;
    } else {
        ++score_.draws;
    }

    if (w == Board::EMPTY) {
        out_ << "It's a draw!\n";
    } else {
        for (const auto& p : players_)
            if (p->getSymbol() == w) out_ << p->getName() << " (" << w << ") wins!\n";
    }
    return w;
}

void Game::resetScore() { score_ = Score{}; }

void Game::printScore() const {
    out_ << "Score  -  X: " << score_.xWins << "   O: " << score_.oWins
         << "   Draws: " << score_.draws << '\n';
}

#include "GameSession.hpp"

#include <stdexcept>

#include "StrategyFactory.hpp"

namespace ttt {

GameSession::GameSession(const GameConfig& config) { configure(config); }

void GameSession::configure(const GameConfig& config) {
    config_ = config;
    rebuildComputer();
    resetScore();
}

void GameSession::setSides(Symbol player1Symbol, bool player1First) {
    config_.player1Symbol = player1Symbol;
    config_.player1First = player1First;
    rebuildComputer();
    newRound();
}

void GameSession::changeDifficulty(Difficulty difficulty) {
    config_.difficulty = difficulty;
    if (computer_) {
        computer_->setStrategy(makeStrategy(difficulty, config_.seed));
    }
}

void GameSession::rebuildComputer() {
    if (config_.mode == GameMode::PlayerVsComputer) {
        computer_ = std::make_unique<ComputerPlayer>(
            player2Symbol(), makeStrategy(config_.difficulty, config_.seed));
    } else {
        computer_.reset();
    }
}

void GameSession::newRound() noexcept {
    board_.reset();
    lastMove_.reset();
    roundScored_ = false;
    turn_ = config_.player1First ? player1Symbol() : player2Symbol();
}

void GameSession::resetScore() noexcept {
    scores_.reset();
    newRound();
}

bool GameSession::isComputerTurn() const noexcept {
    return computer_ != nullptr && !isOver() && turn_ == computer_->symbol();
}

PlaceResult GameSession::playHumanMove(const Move& move) {
    if (isComputerTurn()) {
        throw std::logic_error("GameSession::playHumanMove: it is the computer's turn");
    }
    if (!Board::inBounds(move.row, move.col)) {
        return PlaceResult::OutOfBounds;
    }
    if (isOver()) {
        return PlaceResult::GameOver;
    }
    if (!board_.isEmpty(move.row, move.col)) {
        return PlaceResult::Occupied;
    }
    applyMove(move);
    return PlaceResult::Ok;
}

std::optional<Move> GameSession::playComputerMove() {
    if (!isComputerTurn()) {
        return std::nullopt;
    }
    const Move move = computer_->chooseMove(board_);
    applyMove(move);
    return move;
}

void GameSession::applyMove(const Move& move) {
    if (board_.placeMark(move, turn_) != PlaceResult::Ok) {
        throw std::logic_error("GameSession: illegal move reached applyMove");
    }
    lastMove_ = move;
    turn_ = opponent(turn_);
    recordResultIfOver();
}

void GameSession::recordResultIfOver() noexcept {
    if (roundScored_ || !isOver()) {
        return;
    }
    roundScored_ = true;
    if (const auto win = board_.checkWinner()) {
        (win->winner == player1Symbol() ? scores_.player1Wins : scores_.player2Wins)++;
    } else {
        ++scores_.draws;
    }
}

std::string GameSession::label1() const {
    return config_.mode == GameMode::PlayerVsComputer ? "You" : "Player 1";
}

std::string GameSession::label2() const {
    return config_.mode == GameMode::PlayerVsComputer ? "Computer" : "Player 2";
}

std::string GameSession::labelFor(Symbol s) const {
    return s == player1Symbol() ? label1() : label2();
}

}  // namespace ttt

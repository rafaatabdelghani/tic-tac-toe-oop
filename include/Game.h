#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <memory>
#include "Board.h"
#include "Player.h"

struct Score {
    int xWins = 0;
    int oWins = 0;
    int draws = 0;
};

// Runs the game loop, alternates turns, tracks the score.
// It only knows about Player, never about HumanPlayer or ComputerPlayer.
class Game {
public:
    Game(std::unique_ptr<Player> first, std::unique_ptr<Player> second,
         std::ostream& out = std::cout);

    // Plays one full round. Returns the winner's symbol, or Board::EMPTY for a draw.
    char playRound();

    void resetScore();
    const Score& getScore() const { return score_; }
    const Board& getBoard() const { return board_; }
    void printScore() const;

private:
    Board board_;
    std::unique_ptr<Player> players_[2];
    Score score_;
    std::ostream& out_;
};

#endif

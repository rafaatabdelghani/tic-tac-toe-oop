#ifndef STRATEGIES_H
#define STRATEGIES_H

#include <random>
#include "Strategy.h"

// Easy: any random empty cell.
class RandomStrategy : public Strategy {
public:
    RandomStrategy();
    explicit RandomStrategy(unsigned seed);
    int pickMove(const Board& board, char mySymbol) override;
    std::string name() const override { return "Easy"; }

private:
    std::mt19937 rng_;
};

// Medium: win if possible, otherwise block the opponent, otherwise random.
class MediumStrategy : public Strategy {
public:
    MediumStrategy();
    explicit MediumStrategy(unsigned seed);
    int pickMove(const Board& board, char mySymbol) override;
    std::string name() const override { return "Medium"; }

    // Returns a cell that completes a line for `symbol`, or -1 if none.
    static int findWinningMove(const Board& board, char symbol);

private:
    RandomStrategy fallback_;
};

// Hard: full Minimax search. Never loses.
class MinimaxStrategy : public Strategy {
public:
    int pickMove(const Board& board, char mySymbol) override;
    std::string name() const override { return "Hard"; }

private:
    int minimax(Board& board, char me, char turn, int depth);
};

char opponentOf(char symbol);

#endif

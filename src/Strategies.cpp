#include "Strategies.h"

#include <limits>

char opponentOf(char symbol) { return symbol == 'X' ? 'O' : 'X'; }

// ---------- RandomStrategy (Easy) ----------
RandomStrategy::RandomStrategy() : rng_(std::random_device{}()) {}
RandomStrategy::RandomStrategy(unsigned seed) : rng_(seed) {}

int RandomStrategy::pickMove(const Board& board, char /*mySymbol*/) {
    auto moves = board.availableMoves();
    if (moves.empty()) return -1;
    std::uniform_int_distribution<size_t> dist(0, moves.size() - 1);
    return moves[dist(rng_)];
}

// ---------- MediumStrategy ----------
MediumStrategy::MediumStrategy() = default;
MediumStrategy::MediumStrategy(unsigned seed) : fallback_(seed) {}

int MediumStrategy::findWinningMove(const Board& board, char symbol) {
    for (int cell : board.availableMoves()) {
        Board copy = board;
        copy.placeMark(cell, symbol);
        if (copy.winner() == symbol) return cell;
    }
    return -1;
}

int MediumStrategy::pickMove(const Board& board, char mySymbol) {
    int move = findWinningMove(board, mySymbol);                 // 1) win
    if (move != -1) return move;
    move = findWinningMove(board, opponentOf(mySymbol));         // 2) block
    if (move != -1) return move;
    return fallback_.pickMove(board, mySymbol);                  // 3) random
}

// ---------- MinimaxStrategy (Hard) ----------
// Score from the computer's point of view:
//   win  = +10 - depth  (faster wins are better)
//   loss = depth - 10   (slower losses are better)
//   draw = 0
int MinimaxStrategy::minimax(Board& board, char me, char turn, int depth) {
    char w = board.winner();
    if (w == me) return 10 - depth;
    if (w == opponentOf(me)) return depth - 10;
    if (board.isFull()) return 0;

    bool maximizing = (turn == me);
    int best = maximizing ? std::numeric_limits<int>::min()
                          : std::numeric_limits<int>::max();

    for (int cell : board.availableMoves()) {
        Board next = board;
        next.placeMark(cell, turn);
        int score = minimax(next, me, opponentOf(turn), depth + 1);
        best = maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

int MinimaxStrategy::pickMove(const Board& board, char mySymbol) {
    int bestMove = -1;
    int bestScore = std::numeric_limits<int>::min();
    for (int cell : board.availableMoves()) {
        Board next = board;
        next.placeMark(cell, mySymbol);
        int score = minimax(next, mySymbol, opponentOf(mySymbol), 1);
        if (score > bestScore) {
            bestScore = score;
            bestMove = cell;
        }
    }
    return bestMove;
}

#include "MinimaxStrategy.hpp"

#include <algorithm>
#include <limits>

namespace ttt {

namespace {
constexpr int kNegInf = std::numeric_limits<int>::min() / 2;
constexpr int kPosInf = std::numeric_limits<int>::max() / 2;
}  // namespace

int MinimaxStrategy::minimax(const Board& board, int depth, bool maximizing, Symbol aiSymbol,
                             Symbol oppSymbol, int alpha, int beta) {
    // ---- Terminal states -------------------------------------------------
    if (const auto win = board.checkWinner()) {
        return win->winner == aiSymbol ? kWinScore - depth   // faster win is better
                                       : depth - kWinScore;  // slower loss is better
    }
    if (board.isFull()) {
        return 0;
    }

    // ---- Recursive case --------------------------------------------------
    const Symbol mover = maximizing ? aiSymbol : oppSymbol;
    int best = maximizing ? kNegInf : kPosInf;

    for (const Move& m : board.availableMoves()) {
        Board child = board;  // hypothetical move on a copy (9 cells, trivially cheap)
        (void)child.placeMark(m, mover);
        const int score = minimax(child, depth + 1, !maximizing, aiSymbol, oppSymbol, alpha, beta);

        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (beta <= alpha) {
            break;  // alpha-beta cut-off: this branch cannot change the result
        }
    }
    return best;
}

int MinimaxStrategy::evaluate(const Board& board, Symbol aiSymbol, Symbol oppSymbol,
                              Symbol toMove) {
    return minimax(board, 0, toMove == aiSymbol, aiSymbol, oppSymbol, kNegInf, kPosInf);
}

Move MinimaxStrategy::selectMove(const Board& board, Symbol aiSymbol, Symbol oppSymbol) const {
    requirePlayable(board, "MinimaxStrategy");

    Move bestMove = board.availableMoves().front();
    int bestScore = kNegInf;
    int alpha = kNegInf;

    // Root is a maximizing node: try every move, opponent replies at depth 1.
    for (const Move& m : board.availableMoves()) {
        Board child = board;
        (void)child.placeMark(m, aiSymbol);
        const int score = minimax(child, 1, /*maximizing=*/false, aiSymbol, oppSymbol, alpha,
                                  kPosInf);
        if (score > bestScore) {  // strict '>' keeps the first best move: deterministic
            bestScore = score;
            bestMove = m;
        }
        alpha = std::max(alpha, bestScore);
    }
    return bestMove;
}

}  // namespace ttt

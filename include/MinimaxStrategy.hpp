#pragma once

#include "Strategy.hpp"

namespace ttt {

/// Hard: exhaustive Minimax (with alpha-beta pruning) over the game tree.
///
/// Scoring, always from the AI's point of view:
///   AI wins       ->  +10 - depth   (prefer the fastest win)
///   opponent wins ->  depth - 10    (prefer the slowest loss)
///   draw          ->  0
///
/// The maximizing side is whichever symbol is passed as `aiSymbol`, so the AI
/// works as X or O and whether it moves first or second. The live board is
/// never touched: every hypothetical move is played on a local copy.
class MinimaxStrategy final : public Strategy {
public:
    static constexpr int kWinScore = 10;

    [[nodiscard]] Move selectMove(const Board& board, Symbol aiSymbol,
                                  Symbol oppSymbol) const override;
    [[nodiscard]] Difficulty difficulty() const noexcept override { return Difficulty::Hard; }

    /// Minimax value of `board` from aiSymbol's perspective with `toMove` to play.
    [[nodiscard]] static int evaluate(const Board& board, Symbol aiSymbol, Symbol oppSymbol,
                                      Symbol toMove);

private:
    [[nodiscard]] static int minimax(const Board& board, int depth, bool maximizing,
                                     Symbol aiSymbol, Symbol oppSymbol, int alpha, int beta);
};

}  // namespace ttt

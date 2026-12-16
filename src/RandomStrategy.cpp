#include "RandomStrategy.hpp"

namespace ttt {

Move RandomStrategy::selectMove(const Board& board, Symbol /*aiSymbol*/,
                                Symbol /*oppSymbol*/) const {
    requirePlayable(board, "RandomStrategy");
    const std::vector<Move> moves = board.availableMoves();
    std::uniform_int_distribution<std::size_t> pick(0, moves.size() - 1);
    return moves[pick(rng())];
}

}  // namespace ttt

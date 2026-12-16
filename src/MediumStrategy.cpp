#include "MediumStrategy.hpp"

#include <array>
#include <vector>

namespace ttt {

std::optional<Move> MediumStrategy::findWinningMove(const Board& board, Symbol symbol) {
    for (const Move& m : board.availableMoves()) {
        Board probe = board;  // copy: never mutate the caller's board
        if (probe.placeMark(m, symbol) == PlaceResult::Ok) {
            if (const auto win = probe.checkWinner(); win && win->winner == symbol) {
                return m;
            }
        }
    }
    return std::nullopt;
}

Move MediumStrategy::selectMove(const Board& board, Symbol aiSymbol, Symbol oppSymbol) const {
    requirePlayable(board, "MediumStrategy");

    if (const auto win = findWinningMove(board, aiSymbol)) {
        return *win;  // 1. take the win
    }
    if (const auto block = findWinningMove(board, oppSymbol)) {
        return *block;  // 2. block the opponent
    }
    if (board.isEmpty(1, 1)) {
        return {1, 1};  // 3. center
    }

    const auto pickFree = [&](const auto& candidates) -> std::optional<Move> {
        std::vector<Move> free;
        for (const Move& m : candidates) {
            if (board.isEmpty(m.row, m.col)) {
                free.push_back(m);
            }
        }
        if (free.empty()) {
            return std::nullopt;
        }
        std::uniform_int_distribution<std::size_t> pick(0, free.size() - 1);
        return free[pick(rng())];
    };

    static constexpr std::array<Move, 4> kCorners{{{0, 0}, {0, 2}, {2, 0}, {2, 2}}};
    static constexpr std::array<Move, 4> kEdges{{{0, 1}, {1, 0}, {1, 2}, {2, 1}}};

    if (const auto corner = pickFree(kCorners)) {
        return *corner;  // 4. a corner
    }
    if (const auto edge = pickFree(kEdges)) {
        return *edge;  // 5. whatever is left
    }
    // Unreachable while the game is in progress, kept for safety.
    return board.availableMoves().front();
}

}  // namespace ttt

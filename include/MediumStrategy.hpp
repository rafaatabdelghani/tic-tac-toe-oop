#pragma once

#include "Strategy.hpp"

namespace ttt {

/// Medium: rule-based heuristic.
///   1. Win immediately if possible.
///   2. Otherwise block the opponent's immediate win.
///   3. Otherwise take the center, then a random free corner, then a random edge.
class MediumStrategy final : public RandomizedStrategy {
public:
    explicit MediumStrategy(std::optional<std::uint32_t> seed = std::nullopt)
        : RandomizedStrategy(seed) {}

    [[nodiscard]] Move selectMove(const Board& board, Symbol aiSymbol,
                                  Symbol oppSymbol) const override;
    [[nodiscard]] Difficulty difficulty() const noexcept override { return Difficulty::Medium; }

    /// A move that would complete a line for `symbol`, if one exists.
    [[nodiscard]] static std::optional<Move> findWinningMove(const Board& board, Symbol symbol);
};

}  // namespace ttt

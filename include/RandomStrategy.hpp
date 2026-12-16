#pragma once

#include "Strategy.hpp"

namespace ttt {

/// Easy: picks a uniformly random legal move.
class RandomStrategy final : public RandomizedStrategy {
public:
    explicit RandomStrategy(std::optional<std::uint32_t> seed = std::nullopt)
        : RandomizedStrategy(seed) {}

    [[nodiscard]] Move selectMove(const Board& board, Symbol aiSymbol,
                                  Symbol oppSymbol) const override;
    [[nodiscard]] Difficulty difficulty() const noexcept override { return Difficulty::Easy; }
};

}  // namespace ttt

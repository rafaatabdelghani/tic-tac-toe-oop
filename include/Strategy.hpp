#pragma once
// Strategy pattern: interchangeable move-selection algorithms for the AI.

#include <cstdint>
#include <optional>
#include <random>

#include "Board.hpp"
#include "Types.hpp"

namespace ttt {

/// Interface. Implementations must never modify the board they are given
/// (enforced by the const& parameter).
class Strategy {
public:
    Strategy() = default;
    virtual ~Strategy() = default;

    // Polymorphic, owned through unique_ptr: forbid copying/slicing.
    Strategy(const Strategy&) = delete;
    Strategy& operator=(const Strategy&) = delete;
    Strategy(Strategy&&) = delete;
    Strategy& operator=(Strategy&&) = delete;

    /// Returns a legal move for `aiSymbol`. Precondition: it is aiSymbol's turn
    /// and the game is in progress; otherwise std::logic_error is thrown.
    [[nodiscard]] virtual Move selectMove(const Board& board, Symbol aiSymbol,
                                          Symbol oppSymbol) const = 0;

    [[nodiscard]] virtual Difficulty difficulty() const noexcept = 0;
};

/// Shared base for strategies that need randomness. The engine is `mutable`
/// because drawing a number is not a logical change to the strategy.
/// A fixed seed makes behaviour reproducible in tests.
class RandomizedStrategy : public Strategy {
protected:
    explicit RandomizedStrategy(std::optional<std::uint32_t> seed)
        : rng_(seed.value_or(std::random_device{}())) {}

    [[nodiscard]] std::mt19937& rng() const noexcept { return rng_; }

private:
    mutable std::mt19937 rng_;
};

/// Throws std::logic_error if no move can be made on `board`.
void requirePlayable(const Board& board, const char* who);

}  // namespace ttt

#pragma once

#include <memory>

#include "Player.hpp"
#include "Strategy.hpp"

namespace ttt {

/// AI player. Owns its Strategy (composition) and delegates move selection to it,
/// so difficulty can be swapped at runtime without changing this class.
class ComputerPlayer final : public Player {
public:
    ComputerPlayer(Symbol symbol, std::unique_ptr<Strategy> strategy,
                   std::string name = "Computer");

    [[nodiscard]] Move chooseMove(const Board& board) const override;
    [[nodiscard]] bool isComputer() const noexcept override { return true; }

    /// Replaces the strategy. Throws std::invalid_argument on nullptr.
    void setStrategy(std::unique_ptr<Strategy> strategy);
    [[nodiscard]] const Strategy& strategy() const noexcept { return *strategy_; }

private:
    std::unique_ptr<Strategy> strategy_;
};

}  // namespace ttt

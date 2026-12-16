#pragma once

namespace ttt {

/// Running totals across rounds. Player 1 is "You" in Player-vs-Computer mode.
struct Scoreboard {
    int player1Wins{0};
    int player2Wins{0};
    int draws{0};

    void reset() noexcept { *this = Scoreboard{}; }
    friend bool operator==(const Scoreboard&, const Scoreboard&) = default;
};

}  // namespace ttt

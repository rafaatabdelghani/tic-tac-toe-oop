#pragma once

#include <cstdint>
#include <optional>

#include "Types.hpp"

namespace ttt {

/// Settings chosen before a session starts (shared by the console and GUI front-ends).
struct GameConfig {
    GameMode mode{GameMode::PlayerVsComputer};
    Symbol player1Symbol{Symbol::X};  // Player 1 is "You" in PvC
    bool player1First{true};
    Difficulty difficulty{Difficulty::Hard};
    std::optional<std::uint32_t> seed{};  // fixed seed for reproducible AI (tests)
};

}  // namespace ttt

#pragma once

#include <cstdint>
#include <memory>
#include <optional>

#include "Strategy.hpp"

namespace ttt {

/// Maps a Difficulty to a concrete Strategy (Easy/Medium/Hard).
[[nodiscard]] std::unique_ptr<Strategy> makeStrategy(
    Difficulty difficulty, std::optional<std::uint32_t> seed = std::nullopt);

}  // namespace ttt

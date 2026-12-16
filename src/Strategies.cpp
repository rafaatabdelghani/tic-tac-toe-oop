// Shared helpers + the factory. Each concrete strategy lives in its own .cpp.
#include <stdexcept>
#include <string>

#include "MediumStrategy.hpp"
#include "MinimaxStrategy.hpp"
#include "RandomStrategy.hpp"
#include "StrategyFactory.hpp"

namespace ttt {

void requirePlayable(const Board& board, const char* who) {
    if (board.status() != GameStatus::InProgress) {
        throw std::logic_error(std::string(who) + ": no legal moves, the game is already over");
    }
}

std::unique_ptr<Strategy> makeStrategy(Difficulty difficulty, std::optional<std::uint32_t> seed) {
    switch (difficulty) {
        case Difficulty::Easy: return std::make_unique<RandomStrategy>(seed);
        case Difficulty::Medium: return std::make_unique<MediumStrategy>(seed);
        case Difficulty::Hard: return std::make_unique<MinimaxStrategy>();
    }
    throw std::invalid_argument("makeStrategy: unknown difficulty");
}

}  // namespace ttt

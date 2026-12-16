#pragma once
// Game: orchestrates menus, players, turns, scoring and rendering.

#include <array>
#include <iosfwd>
#include <memory>
#include <optional>
#include <string>

#include "Board.hpp"
#include "ConsoleRenderer.hpp"
#include "GameConfig.hpp"
#include "Player.hpp"
#include "Scoreboard.hpp"
#include "Types.hpp"

namespace ttt {

class ComputerPlayer;

class Game {
public:
    explicit Game(std::istream& in, std::ostream& out);

    /// Interactive main loop: main menu -> setup -> rounds -> post-round menu.
    void run();

    // ---- Programmatic API (used by run() and by the tests) --------------------
    void configure(const GameConfig& config);
    /// Plays one full round on a fresh board; updates and returns the result.
    GameStatus playRound();
    /// New Round: clear the board, keep scores.
    void newRound() noexcept { board_.reset(); }
    /// Reset Score: zero scores and clear the board.
    void resetScore() noexcept;
    /// Swap AI difficulty at runtime (PvC only) via ComputerPlayer::setStrategy.
    void changeDifficulty(Difficulty difficulty);

    [[nodiscard]] const Scoreboard& scores() const noexcept { return scores_; }
    [[nodiscard]] const Board& board() const noexcept { return board_; }
    [[nodiscard]] const GameConfig& config() const noexcept { return config_; }

private:
    enum class PostRoundAction { NewRound, ResetScore, ChangeDifficulty, MainMenu, Quit };

    [[nodiscard]] bool setupFromMenu();  // false => quit
    [[nodiscard]] bool sessionLoop();    // false => quit program
    [[nodiscard]] PostRoundAction postRoundMenu();
    [[nodiscard]] int readChoice(const std::string& prompt, int min, int max);
    [[nodiscard]] Difficulty askDifficulty();

    [[nodiscard]] const Player& playerFor(Symbol s) const;
    [[nodiscard]] std::string label1() const;
    [[nodiscard]] std::string label2() const;
    void recordResult(GameStatus status);
    void announceResult(GameStatus status) const;

    std::istream& in_;
    std::ostream& out_;
    ConsoleRenderer renderer_;
    Board board_;
    Scoreboard scores_;
    GameConfig config_;
    std::array<std::unique_ptr<Player>, 2> players_;  // [0] = Player 1, [1] = Player 2
    ComputerPlayer* computer_{nullptr};  // non-owning view into players_[1] (PvC only)
};

}  // namespace ttt

#pragma once
// GameSession: UI-agnostic, event-driven game state (board, turn, scores, AI).
//
// The console Game pulls moves from Player::chooseMove() in a loop. A GUI is
// event-driven instead: the user clicks a cell whenever they like. GameSession
// models that style. The front-end pushes human moves in and asks the session
// to play the computer's move when it is the computer's turn. It has no Qt
// dependency, so it is unit-tested alongside the rest of the core.

#include <memory>
#include <optional>
#include <string>

#include "Board.hpp"
#include "ComputerPlayer.hpp"
#include "GameConfig.hpp"
#include "Scoreboard.hpp"
#include "Types.hpp"

namespace ttt {

class GameSession {
public:
    explicit GameSession(const GameConfig& config = {});

    /// Applies a whole new configuration: scores are zeroed and a fresh round starts.
    void configure(const GameConfig& config);
    /// Changes symbols / who starts, keeps the scores, starts a fresh round.
    void setSides(Symbol player1Symbol, bool player1First);
    /// Swaps the AI strategy (PvC only) without touching board or scores.
    void changeDifficulty(Difficulty difficulty);

    /// New Round: clear the board, keep scores.
    void newRound() noexcept;
    /// Reset Score: zero scores and clear the board.
    void resetScore() noexcept;

    /// Plays a human move for whoever's turn it is. Throws std::logic_error if it
    /// is the computer's turn. The board is unchanged unless the result is Ok.
    [[nodiscard]] PlaceResult playHumanMove(const Move& move);
    /// Lets the AI move if it is its turn; returns the move played.
    std::optional<Move> playComputerMove();

    [[nodiscard]] bool isComputerTurn() const noexcept;
    [[nodiscard]] bool isOver() const noexcept { return board_.status() != GameStatus::InProgress; }
    [[nodiscard]] GameStatus status() const noexcept { return board_.status(); }
    [[nodiscard]] Symbol currentTurn() const noexcept { return turn_; }
    [[nodiscard]] std::optional<Move> lastMove() const noexcept { return lastMove_; }

    [[nodiscard]] const Board& board() const noexcept { return board_; }
    [[nodiscard]] const Scoreboard& scores() const noexcept { return scores_; }
    [[nodiscard]] const GameConfig& config() const noexcept { return config_; }

    [[nodiscard]] Symbol player1Symbol() const noexcept { return config_.player1Symbol; }
    [[nodiscard]] Symbol player2Symbol() const noexcept { return opponent(config_.player1Symbol); }
    /// "You"/"Computer" in PvC, "Player 1"/"Player 2" in PvP.
    [[nodiscard]] std::string label1() const;
    [[nodiscard]] std::string label2() const;
    [[nodiscard]] std::string labelFor(Symbol s) const;

private:
    void rebuildComputer();
    void applyMove(const Move& move);
    void recordResultIfOver() noexcept;

    Board board_;
    Scoreboard scores_;
    GameConfig config_;
    Symbol turn_{Symbol::X};
    std::optional<Move> lastMove_;
    bool roundScored_{false};
    std::unique_ptr<ComputerPlayer> computer_;  // null in PvP
};

}  // namespace ttt

#include "Game.hpp"

#include <charconv>
#include <istream>
#include <ostream>
#include <stdexcept>

#include "ComputerPlayer.hpp"
#include "Console.hpp"
#include "HumanPlayer.hpp"
#include "StrategyFactory.hpp"

namespace ttt {

using namespace console;

Game::Game(std::istream& in, std::ostream& out) : in_(in), out_(out), renderer_(out) {}

// ============================================================================
// Programmatic API
// ============================================================================

void Game::configure(const GameConfig& config) {
    config_ = config;
    const Symbol s1 = config.player1Symbol;
    const Symbol s2 = opponent(s1);

    if (config.mode == GameMode::PlayerVsPlayer) {
        players_[0] = std::make_unique<HumanPlayer>(s1, "Player 1", in_, out_);
        players_[1] = std::make_unique<HumanPlayer>(s2, "Player 2", in_, out_);
        computer_ = nullptr;
    } else {
        players_[0] = std::make_unique<HumanPlayer>(s1, "You", in_, out_);
        auto ai = std::make_unique<ComputerPlayer>(s2, makeStrategy(config.difficulty, config.seed));
        computer_ = ai.get();  // non-owning; lifetime tied to players_[1]
        players_[1] = std::move(ai);
    }
    resetScore();
}

void Game::resetScore() noexcept {
    scores_.reset();
    board_.reset();
}

void Game::changeDifficulty(Difficulty difficulty) {
    if (computer_ == nullptr) {
        throw std::logic_error("Game::changeDifficulty: only available in Player vs Computer mode");
    }
    computer_->setStrategy(makeStrategy(difficulty, config_.seed));
    config_.difficulty = difficulty;
}

const Player& Game::playerFor(Symbol s) const {
    return players_[0]->symbol() == s ? *players_[0] : *players_[1];
}

std::string Game::label1() const {
    return config_.mode == GameMode::PlayerVsComputer ? "You" : "Player 1";
}

std::string Game::label2() const {
    return config_.mode == GameMode::PlayerVsComputer ? "Computer" : "Player 2";
}

GameStatus Game::playRound() {
    if (!players_[0] || !players_[1]) {
        throw std::logic_error("Game::playRound: call configure() first");
    }
    board_.reset();
    Symbol current = config_.player1First ? players_[0]->symbol() : players_[1]->symbol();

    renderer_.renderRule();
    out_ << "  " << bold(std::string(toString(config_.mode)));
    if (computer_ != nullptr) {
        out_ << dim("  [" + std::string(toString(config_.difficulty)) + "]");
    }
    out_ << "   " << label1() << " = " << symbol(players_[0]->symbol()) << ", " << label2()
         << " = " << symbol(players_[1]->symbol()) << '\n';

    while (board_.status() == GameStatus::InProgress) {
        const Player& player = playerFor(current);
        if (!player.isComputer()) {
            renderer_.renderBoard(board_);
        }

        const Move move = player.chooseMove(board_);
        if (board_.placeMark(move, current) != PlaceResult::Ok) {
            throw std::logic_error("Game::playRound: " + player.name() + " returned an illegal move");
        }
        if (player.isComputer()) {
            out_ << "  " << player.name() << " (" << symbol(current) << ") plays row "
                 << move.row + 1 << ", col " << move.col + 1 << '\n';
        }
        current = opponent(current);
    }

    const GameStatus result = board_.status();
    renderer_.renderBoard(board_);
    recordResult(result);
    announceResult(result);
    renderer_.renderScores(scores_, label1(), label2());
    return result;
}

void Game::recordResult(GameStatus status) {
    switch (status) {
        case GameStatus::Draw: ++scores_.draws; break;
        case GameStatus::XWins:
        case GameStatus::OWins: {
            const Symbol winner = status == GameStatus::XWins ? Symbol::X : Symbol::O;
            (winner == players_[0]->symbol() ? scores_.player1Wins : scores_.player2Wins)++;
            break;
        }
        case GameStatus::InProgress: break;
    }
}

void Game::announceResult(GameStatus status) const {
    if (status == GameStatus::Draw) {
        out_ << "  " << accent("It's a draw!") << '\n';
        return;
    }
    const Symbol winner = status == GameStatus::XWins ? Symbol::X : Symbol::O;
    const Player& p = playerFor(winner);
    if (config_.mode == GameMode::PlayerVsComputer) {
        out_ << "  " << (p.isComputer() ? error("Computer wins!") : success("You win!")) << '\n';
    } else {
        out_ << "  " << success(p.name() + " (" + toChar(winner) + ") wins!") << '\n';
    }
}

// ============================================================================
// Interactive layer
// ============================================================================

int Game::readChoice(const std::string& prompt, int min, int max) {
    while (true) {
        out_ << prompt << std::flush;
        std::string line;
        if (!std::getline(in_, line)) {
            throw InputClosed{};
        }
        const auto b = line.find_first_not_of(" \t\r");
        const auto e = line.find_last_not_of(" \t\r");
        if (b != std::string::npos) {
            int value = 0;
            const char* first = line.data() + b;
            const char* last = line.data() + e + 1;
            const auto [ptr, ec] = std::from_chars(first, last, value);
            if (ec == std::errc{} && ptr == last && value >= min && value <= max) {
                return value;
            }
        }
        out_ << error("  Please enter a number from " + std::to_string(min) + " to " +
                      std::to_string(max) + ".")
             << '\n';
    }
}

Difficulty Game::askDifficulty() {
    out_ << "  1) Easy   2) Medium   3) Hard\n";
    switch (readChoice("  Difficulty: ", 1, 3)) {
        case 1: return Difficulty::Easy;
        case 2: return Difficulty::Medium;
        default: return Difficulty::Hard;
    }
}

bool Game::setupFromMenu() {
    out_ << "\n  1) Player vs Player\n  2) Player vs Computer\n  3) Quit\n";
    const int mode = readChoice("  Select: ", 1, 3);
    if (mode == 3) {
        return false;
    }

    GameConfig cfg;
    cfg.seed = config_.seed;  // preserve a test seed across re-configuration
    if (mode == 1) {
        cfg.mode = GameMode::PlayerVsPlayer;
        out_ << "  Player 1 plays as: 1) " << symbol(Symbol::X) << "  2) " << symbol(Symbol::O) << '\n';
        cfg.player1Symbol = readChoice("  Choice: ", 1, 2) == 1 ? Symbol::X : Symbol::O;
        out_ << "  Who moves first? 1) Player 1  2) Player 2\n";
        cfg.player1First = readChoice("  Choice: ", 1, 2) == 1;
    } else {
        cfg.mode = GameMode::PlayerVsComputer;
        cfg.difficulty = askDifficulty();
        out_ << "  You play as: 1) " << symbol(Symbol::X) << "  2) " << symbol(Symbol::O) << '\n';
        cfg.player1Symbol = readChoice("  Choice: ", 1, 2) == 1 ? Symbol::X : Symbol::O;
        out_ << "  Who moves first? 1) You  2) Computer\n";
        cfg.player1First = readChoice("  Choice: ", 1, 2) == 1;
    }
    configure(cfg);
    return true;
}

Game::PostRoundAction Game::postRoundMenu() {
    const bool pvc = config_.mode == GameMode::PlayerVsComputer;
    out_ << "\n  1) New Round  2) Reset Score  3) Main Menu  4) Quit";
    if (pvc) {
        out_ << "  5) Change Difficulty";
    }
    out_ << '\n';
    switch (readChoice("  Select: ", 1, pvc ? 5 : 4)) {
        case 1: return PostRoundAction::NewRound;
        case 2: return PostRoundAction::ResetScore;
        case 3: return PostRoundAction::MainMenu;
        case 4: return PostRoundAction::Quit;
        default: return PostRoundAction::ChangeDifficulty;
    }
}

bool Game::sessionLoop() {
    while (true) {
        try {
            (void)playRound();
        } catch (const QuitRequested&) {
            out_ << dim("  Round abandoned (not scored).") << '\n';
            return true;  // back to main menu
        }

        switch (postRoundMenu()) {
            case PostRoundAction::NewRound: newRound(); break;
            case PostRoundAction::ResetScore:
                resetScore();
                out_ << success("  Scores reset.") << '\n';
                break;
            case PostRoundAction::ChangeDifficulty: {
                changeDifficulty(askDifficulty());
                out_ << success("  Difficulty set to " + std::string(toString(config_.difficulty)) + ".")
                     << '\n';
                break;
            }
            case PostRoundAction::MainMenu: return true;
            case PostRoundAction::Quit: return false;
        }
    }
}

void Game::run() {
    try {
        while (true) {
            renderer_.renderTitle();
            if (!setupFromMenu() || !sessionLoop()) {
                break;
            }
        }
    } catch (const InputClosed&) {
        out_ << '\n';
    }
    out_ << "  Thanks for playing!\n";
}

}  // namespace ttt

// Unit tests for the Tic-Tac-Toe project. Build: see CMakeLists.txt / build.sh.

#include <functional>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>

#include "Board.hpp"
#include "ComputerPlayer.hpp"
#include "Console.hpp"
#include "Game.hpp"
#include "GameSession.hpp"
#include "HumanPlayer.hpp"
#include "MediumStrategy.hpp"
#include "MinimaxStrategy.hpp"
#include "RandomStrategy.hpp"
#include "StrategyFactory.hpp"
#include "TestFramework.hpp"

using namespace ttt;

namespace {

/// Builds a board from a 9-char picture, e.g. "XO.X.O..." ('.' or ' ' = empty).
/// Ignores turn order on purpose (tests need arbitrary positions) but still uses
/// the validated placeMark API. Because placeMark rejects moves once a line is
/// complete, marks that would complete a line are placed last.
Board boardFrom(std::string_view picture) {
    std::vector<std::pair<Move, Symbol>> pending;
    for (int i = 0; i < Board::kCells; ++i) {
        const char c = picture[static_cast<std::size_t>(i)];
        if (c == 'X' || c == 'O') {
            pending.push_back({{i / 3, i % 3}, c == 'X' ? Symbol::X : Symbol::O});
        }
    }
    Board b;
    while (!pending.empty()) {
        bool placed = false;
        for (auto it = pending.begin(); it != pending.end(); ++it) {
            Board probe = b;
            (void)probe.placeMark(it->first, it->second);
            if (pending.size() == 1 || !probe.checkWinner().has_value()) {
                if (b.placeMark(it->first, it->second) != PlaceResult::Ok) {
                    throw std::logic_error("boardFrom: invalid picture");
                }
                pending.erase(it);
                placed = true;
                break;
            }
        }
        if (!placed) {
            throw std::logic_error("boardFrom: picture has more than one completed line");
        }
    }
    return b;
}

}  // namespace

// ============================================================================
// Board
// ============================================================================

TEST_CASE(board_starts_empty) {
    Board b;
    CHECK_EQ(b.moveCount(), 0);
    CHECK_EQ(b.availableMoves().size(), 9u);
    CHECK(b.status() == GameStatus::InProgress);
    CHECK(!b.checkWinner().has_value());
    CHECK(!b.isDraw());
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) CHECK(b.getCell(r, c) == Cell::Empty);
}

TEST_CASE(board_all_8_win_lines_for_both_symbols) {
    REQUIRE(Board::winningLines().size() == 8u);
    for (const Symbol s : {Symbol::X, Symbol::O}) {
        for (const auto& line : Board::winningLines()) {
            Board b;
            for (const Move& m : line) REQUIRE(b.placeMark(m, s) == PlaceResult::Ok);
            const auto win = b.checkWinner();
            REQUIRE(win.has_value());
            CHECK(win->winner == s);
            CHECK(win->line == line);  // the exact winning line is reported
            CHECK(b.status() == winStatusFor(s));
            CHECK(!b.isDraw());
        }
    }
}

TEST_CASE(board_two_in_a_line_is_not_a_win) {
    for (const auto& line : Board::winningLines()) {
        Board b;
        REQUIRE(b.placeMark(line[0], Symbol::X) == PlaceResult::Ok);
        REQUIRE(b.placeMark(line[1], Symbol::X) == PlaceResult::Ok);
        REQUIRE(b.placeMark(line[2], Symbol::O) == PlaceResult::Ok);
        CHECK(!b.checkWinner().has_value());
    }
}

TEST_CASE(board_draw_detection) {
    // X O X
    // X O O
    // O X X
    const Board b = boardFrom("XOXXOOOXX");
    CHECK(b.isFull());
    CHECK(b.isDraw());
    CHECK(!b.checkWinner().has_value());
    CHECK(b.status() == GameStatus::Draw);
    CHECK(b.availableMoves().empty());
}

TEST_CASE(board_full_with_winner_is_not_draw) {
    // X X X
    // O O X
    // X O O
    const Board b = boardFrom("XXXOOXXOO");
    CHECK(b.isFull());
    CHECK(!b.isDraw());
    CHECK(b.status() == GameStatus::XWins);
}

TEST_CASE(board_rejects_out_of_bounds) {
    Board b;
    CHECK(b.placeMark(-1, 0, Symbol::X) == PlaceResult::OutOfBounds);
    CHECK(b.placeMark(0, -1, Symbol::X) == PlaceResult::OutOfBounds);
    CHECK(b.placeMark(3, 0, Symbol::X) == PlaceResult::OutOfBounds);
    CHECK(b.placeMark(0, 3, Symbol::X) == PlaceResult::OutOfBounds);
    CHECK(b.placeMark(99, 99, Symbol::O) == PlaceResult::OutOfBounds);
    CHECK_EQ(b.moveCount(), 0);
    CHECK_THROWS_AS(b.getCell(3, 0), std::out_of_range);
    CHECK_THROWS_AS(b.getCell(0, -1), std::out_of_range);
    CHECK(!b.isValidMove(-1, 2));
}

TEST_CASE(board_rejects_occupied_cell) {
    Board b;
    REQUIRE(b.placeMark(1, 1, Symbol::X) == PlaceResult::Ok);
    CHECK(b.placeMark(1, 1, Symbol::O) == PlaceResult::Occupied);
    CHECK(b.placeMark(1, 1, Symbol::X) == PlaceResult::Occupied);
    CHECK(b.getCell(1, 1) == Cell::X);  // unchanged
    CHECK_EQ(b.moveCount(), 1);
    CHECK(!b.isValidMove(1, 1));
}

TEST_CASE(board_rejects_moves_after_game_over) {
    Board b = boardFrom("XXX OO    ");
    CHECK(b.placeMark(2, 2, Symbol::O) == PlaceResult::GameOver);
    CHECK(b.getCell(2, 2) == Cell::Empty);
    CHECK(!b.isValidMove(2, 2));
    CHECK(b.availableMoves().empty());
}

TEST_CASE(board_reset_and_snapshot) {
    Board b = boardFrom("XO.......");
    const Board::Grid snap = b.snapshot();
    b.reset();
    CHECK_EQ(b.moveCount(), 0);
    CHECK(b.getCell(0, 0) == Cell::Empty);
    CHECK(snap[0][0] == Cell::X);  // snapshot is an independent copy
    CHECK(snap[0][1] == Cell::O);
}

// ============================================================================
// Strategies
// ============================================================================

TEST_CASE(random_strategy_always_legal) {
    RandomStrategy easy(42);
    const Board b = boardFrom("XO.XO.O..");
    std::set<std::pair<int, int>> seen;
    for (int i = 0; i < 500; ++i) {
        const Move m = easy.selectMove(b, Symbol::X, Symbol::O);
        CHECK(b.isValidMove(m));
        seen.insert({m.row, m.col});
    }
    CHECK_EQ(seen.size(), b.availableMoves().size());  // covers every legal move
}

TEST_CASE(random_strategy_single_cell_left) {
    RandomStrategy easy(7);
    const Board b = boardFrom("XOXXOOOX.");
    CHECK(easy.selectMove(b, Symbol::X, Symbol::O) == (Move{2, 2}));
}

TEST_CASE(strategies_throw_when_game_over) {
    const Board done = boardFrom("XXXOO....");
    CHECK_THROWS_AS(RandomStrategy(1).selectMove(done, Symbol::O, Symbol::X), std::logic_error);
    CHECK_THROWS_AS(MediumStrategy(1).selectMove(done, Symbol::O, Symbol::X), std::logic_error);
    CHECK_THROWS_AS(MinimaxStrategy().selectMove(done, Symbol::O, Symbol::X), std::logic_error);
}

TEST_CASE(medium_takes_immediate_win) {
    MediumStrategy medium(1);
    // O O .      AI = O completes the top row.
    // X X .
    // X . .
    const Board b = boardFrom("OO.XX.X..");
    CHECK(medium.selectMove(b, Symbol::O, Symbol::X) == (Move{0, 2}));
}

TEST_CASE(medium_prefers_win_over_block) {
    MediumStrategy medium(1);
    // X X .      AI = O can win at (1,2); X threatens (0,2). Win wins.
    // O O .
    // X . .
    const Board b = boardFrom("XX.OO.X..");
    CHECK(medium.selectMove(b, Symbol::O, Symbol::X) == (Move{1, 2}));
}

TEST_CASE(medium_blocks_opponent) {
    MediumStrategy medium(1);
    // X . .      AI = O must block the column at (2,0).
    // X O .
    // . . .
    const Board b = boardFrom("X..XO....");
    CHECK(medium.selectMove(b, Symbol::O, Symbol::X) == (Move{2, 0}));
    // Diagonal threat.
    const Board d = boardFrom("XO..X....");
    CHECK(medium.selectMove(d, Symbol::O, Symbol::X) == (Move{2, 2}));
}

TEST_CASE(medium_strategic_fallback) {
    MediumStrategy medium(3);
    CHECK(medium.selectMove(Board{}, Symbol::X, Symbol::O) == (Move{1, 1}));  // center
    const Board centerTaken = boardFrom("....X....");
    for (int i = 0; i < 50; ++i) {
        const Move m = medium.selectMove(centerTaken, Symbol::O, Symbol::X);
        CHECK(m.row != 1 && m.col != 1);  // a corner
    }
}

TEST_CASE(minimax_takes_win_and_blocks) {
    MinimaxStrategy hard;
    CHECK(hard.selectMove(boardFrom("OO.XX.X.."), Symbol::O, Symbol::X) == (Move{0, 2}));
    CHECK(hard.selectMove(boardFrom("XX.OO.X.."), Symbol::O, Symbol::X) == (Move{1, 2}));
    CHECK(hard.selectMove(boardFrom("X..XO...."), Symbol::O, Symbol::X) == (Move{2, 0}));
}

TEST_CASE(minimax_depth_aware_prefers_fastest_win) {
    // X . X     X to move can win now at (0,1) (score 9).
    // . O .     Every other square leads at best to a slower outcome.
    // O . .
    const Board b = boardFrom("X.X.O.O..");
    MinimaxStrategy hard;
    CHECK(hard.selectMove(b, Symbol::X, Symbol::O) == (Move{0, 1}));
    CHECK_EQ(MinimaxStrategy::evaluate(b, Symbol::X, Symbol::O, Symbol::X),
             MinimaxStrategy::kWinScore - 1);
}

TEST_CASE(minimax_scores_terminal_and_empty_positions) {
    // Perfect play from the empty board is a draw, whoever starts.
    CHECK_EQ(MinimaxStrategy::evaluate(Board{}, Symbol::X, Symbol::O, Symbol::X), 0);
    CHECK_EQ(MinimaxStrategy::evaluate(Board{}, Symbol::O, Symbol::X, Symbol::O), 0);
    // Already won for the AI at depth 0 -> +10; lost -> -10.
    const Board xWon = boardFrom("XXXOO....");
    CHECK_EQ(MinimaxStrategy::evaluate(xWon, Symbol::X, Symbol::O, Symbol::O), 10);
    CHECK_EQ(MinimaxStrategy::evaluate(xWon, Symbol::O, Symbol::X, Symbol::O), -10);
}

TEST_CASE(minimax_does_not_mutate_board) {
    const Board original = boardFrom("X...O....");
    const Board copy = original;
    MinimaxStrategy hard;
    (void)hard.selectMove(original, Symbol::X, Symbol::O);
    CHECK(original == copy);
    CHECK_EQ(original.moveCount(), copy.moveCount());
}

TEST_CASE(minimax_works_when_ai_is_O_and_moves_first) {
    // Non-standard opening: O moves first on an empty board.
    MinimaxStrategy hard;
    const Move m = hard.selectMove(Board{}, Symbol::O, Symbol::X);
    CHECK(Board{}.isValidMove(m));
    Board b;
    REQUIRE(b.placeMark(m, Symbol::O) == PlaceResult::Ok);
    CHECK_EQ(MinimaxStrategy::evaluate(b, Symbol::O, Symbol::X, Symbol::X), 0);
}

namespace {

struct Tally {
    long games = 0;
    long aiWins = 0;
    long draws = 0;
    long aiLosses = 0;
};

/// Plays every possible opponent move sequence; AI answers with `ai`.
void exploreAllGames(const Board& board, Symbol toMove, Symbol aiSym, const Strategy& ai,
                     Tally& t) {
    if (const auto win = board.checkWinner()) {
        ++t.games;
        (win->winner == aiSym ? t.aiWins : t.aiLosses)++;
        return;
    }
    if (board.isFull()) {
        ++t.games;
        ++t.draws;
        return;
    }
    if (toMove == aiSym) {
        const Move m = ai.selectMove(board, aiSym, opponent(aiSym));
        Board next = board;
        if (next.placeMark(m, aiSym) != PlaceResult::Ok) {
            ++t.aiLosses;  // an illegal move counts as a failure
            return;
        }
        exploreAllGames(next, opponent(toMove), aiSym, ai, t);
    } else {
        for (const Move& m : board.availableMoves()) {
            Board next = board;
            (void)next.placeMark(m, toMove);
            exploreAllGames(next, opponent(toMove), aiSym, ai, t);
        }
    }
}

}  // namespace

TEST_CASE(minimax_unbeaten_exhaustive_all_four_setups) {
    const MinimaxStrategy hard;
    // (AI symbol, AI moves first?) - covers human picking O with AI going first, etc.
    const std::pair<Symbol, bool> setups[] = {
        {Symbol::X, true}, {Symbol::X, false}, {Symbol::O, true}, {Symbol::O, false}};
    for (const auto& [aiSym, aiFirst] : setups) {
        Tally t;
        exploreAllGames(Board{}, aiFirst ? aiSym : opponent(aiSym), aiSym, hard, t);
        std::cout << "      AI=" << toChar(aiSym) << (aiFirst ? " first " : " second")
                  << ": " << t.games << " games, " << t.aiWins << " AI wins, " << t.draws
                  << " draws, " << t.aiLosses << " losses\n";
        CHECK(t.games > 0);
        CHECK_EQ(t.aiLosses, 0L);
    }
}

TEST_CASE(minimax_vs_minimax_is_draw) {
    const MinimaxStrategy hard;
    Board b;
    Symbol turn = Symbol::X;
    while (b.status() == GameStatus::InProgress) {
        REQUIRE(b.placeMark(hard.selectMove(b, turn, opponent(turn)), turn) == PlaceResult::Ok);
        turn = opponent(turn);
    }
    CHECK(b.status() == GameStatus::Draw);
}

TEST_CASE(easy_and_medium_never_beat_hard) {
    const MinimaxStrategy hard;
    for (std::uint32_t seed = 0; seed < 200; ++seed) {
        for (const Difficulty d : {Difficulty::Easy, Difficulty::Medium}) {
            const auto weak = makeStrategy(d, seed);
            Board b;
            Symbol turn = (seed % 2 == 0) ? Symbol::X : Symbol::O;  // vary who starts
            while (b.status() == GameStatus::InProgress) {
                const Strategy& s = (turn == Symbol::X) ? static_cast<const Strategy&>(hard) : *weak;
                REQUIRE(b.placeMark(s.selectMove(b, turn, opponent(turn)), turn) == PlaceResult::Ok);
                turn = opponent(turn);
            }
            CHECK(b.status() != GameStatus::OWins);  // weak side (O) never wins
        }
    }
}

TEST_CASE(factory_maps_difficulty) {
    CHECK(makeStrategy(Difficulty::Easy)->difficulty() == Difficulty::Easy);
    CHECK(makeStrategy(Difficulty::Medium)->difficulty() == Difficulty::Medium);
    CHECK(makeStrategy(Difficulty::Hard)->difficulty() == Difficulty::Hard);
}

// ============================================================================
// Players
// ============================================================================

TEST_CASE(computer_player_swaps_strategy_at_runtime) {
    ComputerPlayer cpu(Symbol::O, makeStrategy(Difficulty::Easy, 1));
    CHECK(cpu.isComputer());
    CHECK(cpu.symbol() == Symbol::O);
    CHECK(cpu.strategy().difficulty() == Difficulty::Easy);

    cpu.setStrategy(std::make_unique<MinimaxStrategy>());
    CHECK(cpu.strategy().difficulty() == Difficulty::Hard);
    // Hard must block X's top-row threat.
    CHECK(cpu.chooseMove(boardFrom("XX..O....")) == (Move{0, 2}));

    CHECK_THROWS_AS(cpu.setStrategy(nullptr), std::invalid_argument);
    CHECK_THROWS_AS(ComputerPlayer(Symbol::X, nullptr), std::invalid_argument);
}

TEST_CASE(human_parse_move_formats) {
    CHECK(HumanPlayer::parseMove("2 3") == (Move{1, 2}));
    CHECK(HumanPlayer::parseMove("  1,1 ") == (Move{0, 0}));
    CHECK(HumanPlayer::parseMove("5") == (Move{1, 1}));
    CHECK(HumanPlayer::parseMove("9") == (Move{2, 2}));
    CHECK(!HumanPlayer::parseMove("").has_value());
    CHECK(!HumanPlayer::parseMove("0").has_value());
    CHECK(!HumanPlayer::parseMove("10").has_value());
    CHECK(!HumanPlayer::parseMove("4 1").has_value());
    CHECK(!HumanPlayer::parseMove("1 2 3").has_value());
    CHECK(!HumanPlayer::parseMove("a b").has_value());
    CHECK(!HumanPlayer::parseMove("-1 2").has_value());
}

TEST_CASE(human_player_reprompts_until_valid) {
    std::istringstream in("abc\n0 0\n4 4\n1 1\n10\n2 2\n");
    std::ostringstream out;
    HumanPlayer human(Symbol::O, "Tester", in, out);
    const Board b = boardFrom("X........");  // (0,0) is occupied
    CHECK(human.chooseMove(b) == (Move{1, 1}));
    CHECK(out.str().find("already taken") != std::string::npos);
    CHECK(out.str().find("Invalid input") != std::string::npos);
}

TEST_CASE(human_player_quit_and_eof) {
    std::ostringstream out;
    std::istringstream quit("q\n");
    CHECK_THROWS_AS(HumanPlayer(Symbol::X, "A", quit, out).chooseMove(Board{}), QuitRequested);
    std::istringstream empty("");
    CHECK_THROWS_AS(HumanPlayer(Symbol::X, "A", empty, out).chooseMove(Board{}), InputClosed);
}

// ============================================================================
// Game (scripted end-to-end sessions)
// ============================================================================

TEST_CASE(game_pvp_scores_win_then_draw_new_round_keeps_score) {
    // PvP, P1 = X, P1 first.
    // Round 1: X 1, O 4, X 2, O 5, X 3            -> P1 wins (top row)
    // "1" New Round
    // Round 2: X1 O2 X3 O5 X4 O6 X8 O7 X9         -> draw
    // then EOF ends the program.
    std::istringstream in(
        "1\n1\n1\n"
        "1\n4\n2\n5\n3\n"
        "1\n"
        "1\n2\n3\n5\n4\n6\n8\n7\n9\n");
    std::ostringstream out;
    Game game(in, out);
    game.run();
    CHECK_EQ(game.scores().player1Wins, 1);
    CHECK_EQ(game.scores().player2Wins, 0);
    CHECK_EQ(game.scores().draws, 1);
}

TEST_CASE(game_pvp_reset_score_zeroes_scores) {
    // Round 1: P1 wins. "2" Reset Score. Round 2: X5 O1 X9 O4 X2 O7 -> P2 wins. "4" Quit.
    std::istringstream in(
        "1\n1\n1\n"
        "1\n4\n2\n5\n3\n"
        "2\n"
        "5\n1\n9\n4\n2\n7\n"
        "4\n");
    std::ostringstream out;
    Game game(in, out);
    game.run();
    CHECK_EQ(game.scores().player1Wins, 0);
    CHECK_EQ(game.scores().player2Wins, 1);
    CHECK_EQ(game.scores().draws, 0);
    CHECK(out.str().find("Player 2 (O) wins!") != std::string::npos);
}

TEST_CASE(game_pvc_hard_computer_first_as_X_never_loses) {
    // Human = O, Computer (X, Hard) moves first. The human plays the first free
    // cell each turn; the scripted line supplies enough answers for any game.
    std::istringstream in("1\n2\n3\n4\n5\n6\n7\n8\n9\n");
    std::ostringstream out;
    Game game(in, out);
    game.configure({GameMode::PlayerVsComputer, Symbol::O, /*player1First=*/false,
                    Difficulty::Hard, 1u});
    // Re-feeding: HumanPlayer reprompts on taken cells, so cycling 1..9 always works.
    const GameStatus result = game.playRound();
    CHECK(result != GameStatus::OWins);
    CHECK_EQ(game.scores().player1Wins, 0);
    CHECK_EQ(game.scores().player1Wins + game.scores().player2Wins + game.scores().draws, 1);
}

TEST_CASE(game_change_difficulty_uses_set_strategy) {
    std::istringstream in;
    std::ostringstream out;
    Game game(in, out);
    game.configure({GameMode::PlayerVsComputer, Symbol::X, true, Difficulty::Easy, 5u});
    game.changeDifficulty(Difficulty::Hard);
    CHECK(game.config().difficulty == Difficulty::Hard);

    game.configure({GameMode::PlayerVsPlayer, Symbol::X, true, Difficulty::Easy, {}});
    CHECK_THROWS_AS(game.changeDifficulty(Difficulty::Hard), std::logic_error);
}

// ============================================================================
// GameSession (event-driven model used by the Qt GUI)
// ============================================================================

TEST_CASE(session_pvp_win_scores_once_and_blocks_further_moves) {
    GameSession s({GameMode::PlayerVsPlayer, Symbol::X, true, Difficulty::Hard, {}});
    CHECK(!s.isComputerTurn());
    CHECK(s.currentTurn() == Symbol::X);
    // X: 0,0  O: 1,0  X: 0,1  O: 1,1  X: 0,2 -> X (Player 1) wins.
    for (const Move m : {Move{0, 0}, Move{1, 0}, Move{0, 1}, Move{1, 1}, Move{0, 2}}) {
        REQUIRE(s.playHumanMove(m) == PlaceResult::Ok);
    }
    CHECK(s.status() == GameStatus::XWins);
    CHECK_EQ(s.scores().player1Wins, 1);
    CHECK(s.playHumanMove({2, 2}) == PlaceResult::GameOver);
    CHECK_EQ(s.scores().player1Wins, 1);  // counted exactly once
    CHECK(s.lastMove() == (Move{0, 2}));
}

TEST_CASE(session_rejects_invalid_human_moves) {
    GameSession s({GameMode::PlayerVsPlayer, Symbol::X, true, Difficulty::Hard, {}});
    CHECK(s.playHumanMove({3, 0}) == PlaceResult::OutOfBounds);
    REQUIRE(s.playHumanMove({1, 1}) == PlaceResult::Ok);
    CHECK(s.playHumanMove({1, 1}) == PlaceResult::Occupied);
    CHECK(s.currentTurn() == Symbol::O);  // turn did not advance on the bad move
}

TEST_CASE(session_pvc_computer_first_as_O) {
    // Human picks X but lets the computer (O) open the game.
    GameSession s({GameMode::PlayerVsComputer, Symbol::X, /*player1First=*/false,
                   Difficulty::Hard, {}});
    CHECK(s.isComputerTurn());
    CHECK(s.currentTurn() == Symbol::O);
    CHECK_THROWS_AS((void)s.playHumanMove({0, 0}), std::logic_error);
    const auto aiMove = s.playComputerMove();
    REQUIRE(aiMove.has_value());
    CHECK(s.board().getCell(aiMove->row, aiMove->col) == Cell::O);
    CHECK(!s.isComputerTurn());
    CHECK(!s.playComputerMove().has_value());  // not its turn any more
}

TEST_CASE(session_new_round_keeps_scores_reset_clears_them) {
    GameSession s({GameMode::PlayerVsPlayer, Symbol::O, true, Difficulty::Hard, {}});
    // P1 = O starts. O: col 0 wins.
    for (const Move m : {Move{0, 0}, Move{0, 1}, Move{1, 0}, Move{1, 1}, Move{2, 0}}) {
        REQUIRE(s.playHumanMove(m) == PlaceResult::Ok);
    }
    CHECK(s.status() == GameStatus::OWins);
    CHECK_EQ(s.scores().player1Wins, 1);
    s.newRound();
    CHECK_EQ(s.board().moveCount(), 0);
    CHECK(s.currentTurn() == Symbol::O);
    CHECK_EQ(s.scores().player1Wins, 1);
    s.resetScore();
    CHECK(s.scores() == Scoreboard{});
}

TEST_CASE(session_set_sides_and_difficulty) {
    GameSession s({GameMode::PlayerVsComputer, Symbol::X, true, Difficulty::Easy, 3u});
    REQUIRE(s.playHumanMove({1, 1}) == PlaceResult::Ok);
    s.changeDifficulty(Difficulty::Hard);  // swaps strategy, keeps the board
    CHECK(s.config().difficulty == Difficulty::Hard);
    CHECK_EQ(s.board().moveCount(), 1);
    s.setSides(Symbol::O, false);  // human = O, computer (X) starts
    CHECK_EQ(s.board().moveCount(), 0);
    CHECK(s.isComputerTurn());
    CHECK(s.currentTurn() == Symbol::X);
    CHECK(s.label1() == "You");
    CHECK(s.labelFor(Symbol::X) == "Computer");
}

TEST_CASE(session_hard_ai_never_loses_against_every_human_line) {
    // Exhaustive: replays every possible sequence of human moves through the
    // GameSession API (exactly what the GUI does) and checks the AI never loses.
    for (const bool humanFirst : {true, false}) {
        long losses = 0;
        long games = 0;
        std::function<void(const std::vector<Move>&)> run = [&](const std::vector<Move>& humanMoves) {
            GameSession s({GameMode::PlayerVsComputer, Symbol::O, humanFirst, Difficulty::Hard, {}});
            std::size_t i = 0;
            while (!s.isOver()) {
                if (s.isComputerTurn()) {
                    (void)s.playComputerMove();
                } else if (i < humanMoves.size()) {
                    REQUIRE(s.playHumanMove(humanMoves[i++]) == PlaceResult::Ok);
                } else {
                    for (const Move& m : s.board().availableMoves()) {
                        auto extended = humanMoves;
                        extended.push_back(m);
                        run(extended);
                    }
                    return;
                }
            }
            ++games;
            if (s.scores().player1Wins > 0) ++losses;
        };
        run({});
        CHECK(games > 0);
        CHECK_EQ(losses, 0L);
    }
}

int main() {
    console::setColorEnabled(false);  // keep test output plain
    std::cout << "Running Tic-Tac-Toe unit tests\n\n";
    return testfw::runAll();
}

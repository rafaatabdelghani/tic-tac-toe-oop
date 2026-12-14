// Simple self-contained test runner (no external libraries needed).
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Board.h"
#include "ComputerPlayer.h"
#include "Game.h"
#include "HumanPlayer.h"
#include "Strategies.h"

static int passed = 0, failed = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) {                                                          \
            ++passed;                                                        \
        } else {                                                             \
            ++failed;                                                        \
            std::cout << "  FAILED: " #cond " (line " << __LINE__ << ")\n"; \
        }                                                                    \
    } while (0)

// Builds a board from a 9-char string, e.g. "XO X  O X" (space = empty).
// Uses direct placement order that is always valid for the test layouts.
static Board make(const std::string& s) {
    Board b;
    for (int i = 0; i < 9; ++i)
        if (s[i] != ' ') b.placeMark(i, s[i]);
    return b;
}

// A player that plays a fixed list of moves (for testing Game).
class ScriptedPlayer : public Player {
public:
    ScriptedPlayer(char symbol, std::vector<int> moves)
        : Player(std::string("Scripted ") + symbol, symbol), moves_(std::move(moves)) {}
    int chooseMove(const Board&) override { return moves_.at(next_++); }

private:
    std::vector<int> moves_;
    size_t next_ = 0;
};

// ---------------- Board: win conditions ----------------
void testAllWinLinesForBothPlayers() {
    for (char p : {'X', 'O'}) {
        for (const auto& line : Board::LINES) {
            Board b;
            for (int cell : line) b.placeMark(cell, p);
            CHECK(b.winner() == p);
            CHECK(b.isGameOver());
            CHECK(!b.isDraw());
        }
    }
}

void testRowsColumnsDiagonalsExplicitly() {
    CHECK(make("XXXOO    ").winner() == 'X');  // top row
    CHECK(make("OO XXX   ").winner() == 'X');  // middle row
    CHECK(make("OO    XXX").winner() == 'X');  // bottom row
    CHECK(make("OXXO  O  ").winner() == 'O');  // left column
    CHECK(make("XOX O  O ").winner() == 'O');  // middle column
    CHECK(make("XXOX O  O").winner() == 'O');  // right column
    CHECK(make("XOOOX   X").winner() == 'X');  // main diagonal
    CHECK(make("XXO O OX ").winner() == 'O');  // anti diagonal
}

void testWinOnLastMove() {
    // Board is full and X wins with the 9th mark: must be a win, not a draw.
    Board b = make("XOXOXOOXX");
    CHECK(b.winner() == 'X');
    CHECK(b.isFull());
    CHECK(!b.isDraw());
}

// ---------------- Board: draw conditions ----------------
void testDraws() {
    const char* draws[] = {"XOXXOOOXX", "XXOOOXXOX", "OXOXXOXOX"};
    for (const char* d : draws) {
        Board b = make(d);
        CHECK(b.winner() == Board::EMPTY);
        CHECK(b.isFull());
        CHECK(b.isDraw());
        CHECK(b.isGameOver());
    }
}

void testNotOverYet() {
    Board b = make("XO       ");
    CHECK(b.winner() == Board::EMPTY);
    CHECK(!b.isDraw());
    CHECK(!b.isGameOver());
    CHECK(b.availableMoves().size() == 7);
}

// ---------------- Board: encapsulation / validation ----------------
void testInvalidMovesRejected() {
    Board b;
    CHECK(!b.placeMark(-1, 'X'));
    CHECK(!b.placeMark(9, 'X'));
    CHECK(!b.placeMark(0, 'Z'));
    CHECK(b.placeMark(0, 'X'));
    CHECK(!b.placeMark(0, 'O'));  // occupied
    CHECK(b.getCell(0) == 'X');

    Board won = make("XXXOO    ");
    CHECK(!won.placeMark(8, 'O'));  // no moves after the game is over

    b.reset();
    CHECK(b.availableMoves().size() == 9);
}

// ---------------- Strategies ----------------
void testRandomStrategyPicksEmptyCell() {
    RandomStrategy s(42);
    Board b = make("XOXOXO   ");
    for (int i = 0; i < 50; ++i) {
        int m = s.pickMove(b, 'X');
        CHECK(b.isCellEmpty(m));
    }
}

void testMediumWinsWhenPossible() {
    MediumStrategy s(1);
    CHECK(s.pickMove(make("XX OO    "), 'X') == 2);
}

void testMediumBlocks() {
    MediumStrategy s(1);
    CHECK(s.pickMove(make("OO X     "), 'X') == 2);
}

void testMinimaxTakesWin() {
    MinimaxStrategy s;
    CHECK(s.pickMove(make("OO XX    "), 'O') == 2);
}

void testMinimaxBlocks() {
    MinimaxStrategy s;
    CHECK(s.pickMove(make("XX O     "), 'O') == 2);
}

// Plays every possible opponent move sequence against Minimax.
// Minimax must never lose. Returns number of games checked.
int exploreAll(Board b, char cpu, char turn, MinimaxStrategy& s, bool& lost) {
    if (b.isGameOver()) {
        if (b.winner() == opponentOf(cpu)) lost = true;
        return 1;
    }
    if (turn == cpu) {
        b.placeMark(s.pickMove(b, cpu), cpu);
        return exploreAll(b, cpu, opponentOf(turn), s, lost);
    }
    int total = 0;
    for (int m : b.availableMoves()) {
        Board next = b;
        next.placeMark(m, turn);
        total += exploreAll(next, cpu, opponentOf(turn), s, lost);
    }
    return total;
}

void testMinimaxIsUnbeatable() {
    MinimaxStrategy s;
    bool lost = false;
    int games1 = exploreAll(Board(), 'O', 'X', s, lost);  // human first
    int games2 = exploreAll(Board(), 'X', 'X', s, lost);  // computer first
    CHECK(!lost);
    CHECK(games1 > 0 && games2 > 0);
}

// ---------------- Polymorphism / Strategy pattern ----------------
void testComputerPlayerCanChangeStrategy() {
    ComputerPlayer cpu('X', std::make_unique<RandomStrategy>(3));
    CHECK(cpu.strategyName() == "Easy");
    cpu.setStrategy(std::make_unique<MinimaxStrategy>());
    CHECK(cpu.strategyName() == "Hard");
    CHECK(cpu.chooseMove(make("XX OO    ")) == 2);
}

void testHumanPlayerValidatesInput() {
    std::istringstream in("abc\n0\n1\n5\n");  // bad, out of range, taken, valid
    std::ostringstream out;
    HumanPlayer h("Tester", 'O', in, out);
    Board b = make("X        ");
    CHECK(h.chooseMove(b) == 4);
}

// ---------------- Game ----------------
void testGameXWinsAndScores() {
    std::ostringstream out;
    Game g(std::make_unique<ScriptedPlayer>('X', std::vector<int>{0, 1, 2}),
           std::make_unique<ScriptedPlayer>('O', std::vector<int>{3, 4}), out);
    CHECK(g.playRound() == 'X');
    CHECK(g.getScore().xWins == 1);
    CHECK(g.getScore().oWins == 0);
    g.resetScore();
    CHECK(g.getScore().xWins == 0);
}

void testGameDrawScores() {
    std::ostringstream out;
    // Produces XOXXOOOXX
    Game g(std::make_unique<ScriptedPlayer>('X', std::vector<int>{0, 2, 3, 7, 8}),
           std::make_unique<ScriptedPlayer>('O', std::vector<int>{1, 4, 5, 6}), out);
    CHECK(g.playRound() == Board::EMPTY);
    CHECK(g.getScore().draws == 1);
}

void testHardVsHardIsAlwaysDraw() {
    std::ostringstream out;
    Game g(std::make_unique<ComputerPlayer>('X', std::make_unique<MinimaxStrategy>()),
           std::make_unique<ComputerPlayer>('O', std::make_unique<MinimaxStrategy>()), out);
    CHECK(g.playRound() == Board::EMPTY);
}

int main() {
    std::vector<std::pair<std::string, std::function<void()>>> tests = {
        {"All 8 win lines for X and O", testAllWinLinesForBothPlayers},
        {"Rows, columns, diagonals", testRowsColumnsDiagonalsExplicitly},
        {"Win on the last (9th) move", testWinOnLastMove},
        {"Draw boards", testDraws},
        {"Game not over yet", testNotOverYet},
        {"Invalid moves rejected", testInvalidMovesRejected},
        {"Easy picks an empty cell", testRandomStrategyPicksEmptyCell},
        {"Medium wins when possible", testMediumWinsWhenPossible},
        {"Medium blocks", testMediumBlocks},
        {"Minimax takes the win", testMinimaxTakesWin},
        {"Minimax blocks", testMinimaxBlocks},
        {"Minimax is unbeatable", testMinimaxIsUnbeatable},
        {"Strategy can be swapped", testComputerPlayerCanChangeStrategy},
        {"Human input validation", testHumanPlayerValidatesInput},
        {"Game: X wins + score", testGameXWinsAndScores},
        {"Game: draw + score", testGameDrawScores},
        {"Hard vs Hard is a draw", testHardVsHardIsAlwaysDraw},
    };
    for (auto& [name, fn] : tests) {
        int before = failed;
        fn();
        std::cout << (failed == before ? "[PASS] " : "[FAIL] ") << name << '\n';
    }
    std::cout << "\n" << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

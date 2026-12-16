# Project 3 — Tic-Tac-Toe (X-O) in Modern C++20

[![CI](https://github.com/rafaatabdelghani/tic-tac-toe-oop/actions/workflows/ci.yml/badge.svg)](https://github.com/rafaatabdelghani/tic-tac-toe-oop/actions/workflows/ci.yml)

A Tic-Tac-Toe game with Player-vs-Player and Player-vs-Computer modes and three AI levels: Easy (random), Medium (heuristic) and Hard (Minimax, never loses). It comes with two front-ends that share the same game core:

* **Console version** (`tictactoe`): needs nothing beyond the standard library.
* **Qt 6 desktop version** (`tictactoe_gui`): animated board, winning-line highlight and score cards.

![GUI screenshot](docs/screenshot.png)

## Run the GUI (Ubuntu / WSL)

```sh
sudo apt install -y cmake qt6-base-dev fonts-dejavu-core
./build_gui.sh                # builds everything, runs the tests, opens the window
./build/tictactoe_gui         # later runs
```

In the window, click a cell or press **1**–**9** to play, and press **N** for a new round. Changing **Game mode** starts a fresh scoreboard. Changing **You play** or **First move** starts a new round and keeps the scores. Changing **Difficulty** swaps the AI on the spot through `ComputerPlayer::setStrategy`, even mid-round.

On Windows 11 the GUI runs inside WSL, which shows Linux windows on the Windows desktop (WSLg).

## Build & run

```sh
# Option A: plain clang++ (builds the game and the tests, then runs the tests)
./build.sh
./bin/tictactoe            # play
./bin/tictactoe --no-color # or: NO_COLOR=1 ./bin/tictactoe

# Option B: CMake
cmake -S . -B build -DCMAKE_CXX_COMPILER=clang++
cmake --build build
ctest --test-dir build     # or ./build/ttt_tests
./build/tictactoe
```

Verified with **clang++ 18** and **g++ 13** using `-std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion`: zero warnings. All 39 tests pass, including under AddressSanitizer and UBSan.

### Controls
* Moves: `row col` (e.g. `2 3` or `2,3`), or a single cell number `1`–`9`. Empty cells on the board show their number.
* `q` during a move abandons the round (it is not scored) and returns to the main menu.
* After each round: **1** New Round (keeps scores) · **2** Reset Score (zeroes scores and clears the board) · **3** Main Menu · **4** Quit · **5** Change Difficulty (PvC only, uses `ComputerPlayer::setStrategy`).

## Project layout

```
include/
  Types.hpp            enum class Cell, Symbol, GameMode, Difficulty, GameStatus; Move; helpers
  Board.hpp            Board (encapsulated 3x3 grid), PlaceResult, WinInfo
  Player.hpp           abstract Player
  HumanPlayer.hpp      HumanPlayer + QuitRequested / InputClosed exceptions
  ComputerPlayer.hpp   ComputerPlayer (owns std::unique_ptr<Strategy>)
  Strategy.hpp         Strategy interface + RandomizedStrategy base
  RandomStrategy.hpp   Easy
  MediumStrategy.hpp   Medium
  MinimaxStrategy.hpp  Hard
  StrategyFactory.hpp  makeStrategy(Difficulty)
  Console.hpp          ANSI color helpers
  ConsoleRenderer.hpp  ConsoleRenderer, Scoreboard
  Game.hpp             console Game controller
  GameConfig.hpp       GameConfig (mode, symbols, who starts, difficulty)
  Scoreboard.hpp       Scoreboard
  GameSession.hpp      event-driven, UI-agnostic game model used by the GUI
src/                   one .cpp per class + main.cpp
gui/                   Qt 6 front-end
  MainWindow.hpp/.cpp  window, settings, status, scores, buttons
  BoardWidget.hpp/.cpp custom-painted animated board (QPainter)
  Theme.hpp            colours + stylesheet in one place
  main_gui.cpp
tests/
  TestFramework.hpp    ~100-line dependency-free test runner
  test_main.cpp        39 test cases
CMakeLists.txt, build.sh, build_gui.sh
```

## Design notes

| Requirement | How it is met |
|---|---|
| Scoped enums | `Cell`, `Symbol`, `GameMode`, `Difficulty`, `GameStatus`, plus `PlaceResult`. `Symbol` and `Cell` are separate types, so a player's symbol can never be "Empty". |
| Encapsulated Board | `std::array<std::array<Cell,3>,3>` is private. The only mutators are `placeMark` (checks bounds, occupancy and whether the game is already over, and returns a `PlaceResult`) and `reset`. `getCell` throws `std::out_of_range`. `grid()` returns a const view and `snapshot()` returns a copy. |
| RAII / smart pointers | Players are held in `std::array<std::unique_ptr<Player>,2>` and each `ComputerPlayer` owns a `std::unique_ptr<Strategy>`. There is no `new`/`delete` and no C arrays. The `Game::computer_` pointer is explicitly **non-owning**, and its lifetime is tied to `players_[1]`. |
| Virtual destructors | `Player` and `Strategy` declare `virtual ~X() = default`. Copy and move are deleted on both polymorphic bases to prevent slicing. |
| const-correctness | Boards are passed as `const Board&` everywhere. `chooseMove` and `selectMove` are `const`. The RNG is a `mutable` member of `RandomizedStrategy`, because drawing a number is not a logical state change. |
| Testability | `HumanPlayer` and `Game` take `std::istream&`/`std::ostream&`, so tests can drive whole sessions with `std::istringstream`. Strategies accept an optional seed for reproducible results. |
| SRP | `Game` decides *what* happens, `ConsoleRenderer` decides *how* it looks, `Board` knows the rules, and each `Strategy` only picks moves. |
| Model / view separation | The GUI contains **no game rules**. `MainWindow` turns clicks into `GameSession` calls and redraws from its state. `BoardWidget` only paints and emits `cellClicked`. `GameSession` has no Qt dependency, so its logic is unit-tested with the rest of the core. |

## UML class diagram

```mermaid
classDiagram
    direction TB

    class Cell { <<enumeration>> Empty X O }
    class Symbol { <<enumeration>> X O }
    class GameMode { <<enumeration>> PlayerVsPlayer PlayerVsComputer }
    class Difficulty { <<enumeration>> Easy Medium Hard }
    class GameStatus { <<enumeration>> InProgress XWins OWins Draw }
    class Move { <<struct>> +int row +int col }

    class Board {
        -array~array~Cell,3~,3~ grid_
        -int moveCount_
        +placeMark(row, col, Symbol) PlaceResult
        +getCell(row, col) Cell
        +grid() const Grid&
        +snapshot() Grid
        +isValidMove(row, col) bool
        +checkWinner() optional~WinInfo~
        +isDraw() bool
        +status() GameStatus
        +availableMoves() vector~Move~
        +reset()
        +winningLines()$ array~Line,8~
    }

    class Player {
        <<abstract>>
        -Symbol symbol_
        -string name_
        +~Player() virtual
        +symbol() Symbol
        +name() string
        +chooseMove(const Board&)* Move
        +isComputer() bool
    }
    class HumanPlayer {
        -istream& in_
        -ostream& out_
        +chooseMove(const Board&) Move
        +parseMove(string_view)$ optional~Move~
    }
    class ComputerPlayer {
        -unique_ptr~Strategy~ strategy_
        +chooseMove(const Board&) Move
        +setStrategy(unique_ptr~Strategy~)
        +strategy() const Strategy&
    }

    class Strategy {
        <<interface>>
        +~Strategy() virtual
        +selectMove(const Board&, Symbol ai, Symbol opp)* Move
        +difficulty()* Difficulty
    }
    class RandomizedStrategy {
        <<abstract>>
        -mutable mt19937 rng_
        #rng() mt19937&
    }
    class RandomStrategy { +selectMove() Move }
    class MediumStrategy {
        +selectMove() Move
        +findWinningMove(const Board&, Symbol)$ optional~Move~
    }
    class MinimaxStrategy {
        +selectMove() Move
        +evaluate(const Board&, Symbol, Symbol, Symbol)$ int
        -minimax(const Board&, depth, maximizing, ai, opp, alpha, beta)$ int
    }
    class StrategyFactory { <<utility>> +makeStrategy(Difficulty, seed)$ unique_ptr~Strategy~ }

    class Game {
        -Board board_
        -Scoreboard scores_
        -GameConfig config_
        -array~unique_ptr~Player~,2~ players_
        -ComputerPlayer* computer_
        -ConsoleRenderer renderer_
        +run()
        +configure(GameConfig)
        +playRound() GameStatus
        +newRound()
        +resetScore()
        +changeDifficulty(Difficulty)
        +scores() Scoreboard
    }
    class GameConfig { <<struct>> mode player1Symbol player1First difficulty seed }
    class Scoreboard { <<struct>> player1Wins player2Wins draws +reset() }
    class ConsoleRenderer {
        -ostream& out_
        +renderBoard(const Board&)
        +renderScores(Scoreboard, label1, label2)
    }

    class GameSession {
        -Board board_
        -Scoreboard scores_
        -GameConfig config_
        -Symbol turn_
        -unique_ptr~ComputerPlayer~ computer_
        +configure(GameConfig)
        +setSides(Symbol, bool)
        +changeDifficulty(Difficulty)
        +playHumanMove(Move) PlaceResult
        +playComputerMove() optional~Move~
        +isComputerTurn() bool
        +newRound()
        +resetScore()
    }
    class MainWindow {
        <<QWidget>>
        -GameSession session_
        -QTimer aiTimer_
        -BoardWidget* board_
        -onCellClicked(row, col)
        -refresh()
    }
    class BoardWidget {
        <<QWidget>>
        -Board board_
        -QVariantAnimation markAnim_
        -QVariantAnimation winAnim_
        +setState(const Board&, lastMove, interactive, toMove)
        +cellClicked(row, col) signal
    }

    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    Strategy <|.. RandomizedStrategy
    Strategy <|.. MinimaxStrategy
    RandomizedStrategy <|-- RandomStrategy
    RandomizedStrategy <|-- MediumStrategy

    ComputerPlayer *-- "1" Strategy : owns (unique_ptr)
    Game *-- "1" Board
    Game *-- "2" Player : owns (unique_ptr)
    Game *-- "1" Scoreboard
    Game *-- "1" GameConfig
    Game *-- "1" ConsoleRenderer
    Game ..> StrategyFactory : creates strategies
    StrategyFactory ..> Strategy : creates

    Player ..> Board : reads (const&)
    Strategy ..> Board : reads (const&)
    ConsoleRenderer ..> Board : reads (const&)
    GameSession *-- "1" Board
    GameSession *-- "1" Scoreboard
    GameSession *-- "1" GameConfig
    GameSession *-- "0..1" ComputerPlayer : owns (PvC)
    MainWindow *-- "1" GameSession
    MainWindow *-- "1" BoardWidget
    BoardWidget ..> Board : draws (copy)
    Board ..> Move
    Board ..> Cell
    Board ..> GameStatus
    Player ..> Symbol
    Game ..> GameMode
    Game ..> Difficulty
```

Legend: `<|--` inheritance · `<|..` interface realization · `*--` composition (ownership) · `..>` dependency (uses).

## The Minimax algorithm (Hard)

### Idea
Tic-Tac-Toe is a finite, two-player, zero-sum game with perfect information. Minimax looks at every possible continuation and assumes both sides play perfectly:

* At nodes where the **AI** moves (**maximizing**), it picks the child with the highest score.
* At nodes where the **opponent** moves (**minimizing**), it assumes they pick the child with the lowest score.

The value that comes back to the root is the best result the AI can *guarantee* against any opponent. The AI plays the root move that achieves it.

### Scoring (from the AI's point of view)

| Terminal state | Score |
|---|---|
| AI wins at depth *d* | `+10 − d` |
| Opponent wins at depth *d* | `d − 10` |
| Draw | `0` |

*Depth* is the number of half-moves from the current position. The depth term matters in two ways:
* Among winning lines, the AI prefers the **fastest** win: winning now scores 9, while winning in three plies scores 7. Without the depth term it might "play with its food" and delay a win it has already secured.
* Among losing lines (which can only arise from positions that were already lost), it prefers the **slowest** loss. That gives an imperfect opponent the most chances to go wrong.

Since the game lasts at most 9 plies, `|score| ≥ 1` for every decisive result, so a win always beats a draw and a draw always beats a loss.

### Dynamic maximizer/minimizer
The strategy does **not** assume that X moves first or that the AI is X. `selectMove(board, aiSymbol, oppSymbol)` makes `aiSymbol` the maximizer and `oppSymbol` the minimizer, and the root is always a maximizing node (it is the AI's turn). The board's piece counts are never used to infer whose turn it is. This is why the AI works in all four setups: AI as X or O, moving first or second. That includes a human picking **O** and letting the computer open.

### No mutation of the live board
`selectMove` receives `const Board&`. Each hypothetical move is played on a **copy** (`Board child = board; child.placeMark(...)`). A `Board` is 9 one-byte cells plus a counter, so copying it is cheaper than make/unmake bookkeeping, and the game's real board is never touched. A test checks this.

### Pseudocode
```
minimax(board, depth, maximizing, α, β):
    if board has a winner: return (winner == ai) ? 10 - depth : depth - 10
    if board is full:      return 0
    best = maximizing ? -∞ : +∞
    for each empty cell m:
        child = copy(board); child.place(m, maximizing ? ai : opp)
        score = minimax(child, depth + 1, !maximizing, α, β)
        if maximizing: best = max(best, score); α = max(α, best)
        else:          best = min(best, score); β = min(β, best)
        if β ≤ α: break          # alpha-beta cut-off
    return best

selectMove(board): return argmax over m of minimax(board + m, 1, false, ...)
                   (ties resolved by keeping the first best move in row-major order)
```

### Alpha-beta pruning
`α` is the best score the maximizer can already guarantee, and `β` is the best the minimizer can guarantee. Once `β ≤ α`, the current branch cannot affect the final choice, so the rest of it is skipped. Pruning returns **exactly the same root value** as plain Minimax; it only visits fewer nodes.

### Complexity
Let *b* be the branching factor and *d* the depth. For Tic-Tac-Toe *b ≤ 9* and *d ≤ 9*.

| | Time | Space |
|---|---|---|
| Plain Minimax | O(b^d), bounded by 9! = 362,880 move sequences | O(d) recursion stack, plus one 9-cell board copy per level |
| With alpha-beta | best case about O(b^(d/2)) | O(d) |

Node counts measured on this implementation, for a full search from the empty board:

* plain Minimax: **549,946** nodes (255,168 distinct complete games)
* with alpha-beta: **20,866** nodes, about 26× fewer

Even the worst case (the AI's first move on an empty board) takes well under a millisecond with pruning. From any later position the tree is far smaller. Because the game has only 5,478 reachable positions, a transposition table (memoisation) could make the search essentially free. That isn't needed here.

### Why Hard can't be beaten
Perfect play from the empty board is a draw (value 0). Minimax always chooses a move whose guaranteed value is the maximum available, so it never moves into a position with a negative value. The test `minimax_unbeaten_exhaustive_all_four_setups` confirms this directly: it plays **every** possible opponent move sequence against the AI in all four setups and checks for zero losses:

```
AI=X first : 73 games, 71 AI wins, 2 draws, 0 losses
AI=X second: 569 games, 386 AI wins, 183 draws, 0 losses
AI=O first : 73 games, 71 AI wins, 2 draws, 0 losses
AI=O second: 569 games, 386 AI wins, 183 draws, 0 losses
```

## The other strategies
* **Easy, `RandomStrategy`**: picks a move from `availableMoves()` with `std::uniform_int_distribution`, so every legal move is equally likely.
* **Medium, `MediumStrategy`**: (1) completes its own line if it can; (2) otherwise blocks the opponent's immediate win; (3) otherwise takes the center, then a random free corner, then a random edge. It plays reasonably but can be beaten with a fork, i.e. two threats at once.

## Tests (`tests/test_main.cpp`, 39 cases)
* **Board**: empty start; **all 8 win lines for both X and O**, with the exact winning line reported; two in a line is not a win; draw detection; a full board with a winner is not a draw; **invalid moves** (out of bounds in every direction, occupied cell, moves after the game is over); `getCell` throws; reset and snapshot independence.
* **Easy**: always legal and covers every legal move; picks the only cell left.
* **Medium**: **takes an immediate win**; prefers winning to blocking; **blocks** column and diagonal threats; falls back to the center, then corners.
* **Hard**: wins and blocks; prefers the fastest win (score `10 − 1`); evaluates the empty board as 0; does not mutate the board; works when the AI is O and moves first; **exhaustive unbeaten proof in all 4 setups**; Hard vs Hard is a draw; Easy and Medium never beat Hard over 400 seeded games.
* **Players**: strategy swap at runtime and null rejection; move parsing; re-prompting on bad input; quit and EOF.
* **GameSession** (the GUI's model): a win is scored exactly once and blocks further moves; invalid clicks don't advance the turn; the computer opens when it should; New Round keeps the scores and Reset Score zeroes them; side and difficulty changes; an exhaustive check, through the GUI's own API, that Hard never loses.
* **Game**: scripted PvP sessions that check win/draw scoring, that New Round keeps scores, that Reset Score zeroes them, that Hard never loses in a PvC round, and that `changeDifficulty` is rejected in PvP.

## Notes
* Colors use standard ANSI escapes. They work in Linux and macOS terminals and in Windows Terminal. On the legacy Windows console, use `--no-color`. The board's box-drawing characters need a UTF-8 terminal.
* Strict turn order (X/O alternation) is enforced by `Game`, not by `Board`. That lets `Board` represent any position, which the tests and the AI's search both need. Rule enforcement on the board itself is limited to bounds, occupancy and game-over.

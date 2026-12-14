# Tic-Tac-Toe (X-O) — OOP Project in C++

A console Tic-Tac-Toe game with two modes, **Player vs Player** and
**Player vs Computer**, and three computer difficulty levels.

## Features

- Two game modes: Player vs Player and Player vs Computer
- Computer difficulty levels:
  - **Easy**: random moves
  - **Medium**: wins when it can, blocks when it must
  - **Hard**: Minimax, unbeatable
- Choose to play as X or O, and who moves first
- Turn management, move validation, win and draw detection
- Score tracking across rounds, new round and reset score options

## How to build and run

### With g++

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o tictactoe
./tictactoe
```

Run the tests:

```bash
g++ -std=c++17 -Iinclude tests/tests.cpp src/Board.cpp src/HumanPlayer.cpp src/ComputerPlayer.cpp src/Strategies.cpp src/Game.cpp -o run_tests
./run_tests
```

### With CMake

```bash
cmake -S . -B build
cmake --build build
./build/tictactoe
./build/tests
```

On Windows the files are `tictactoe.exe` and `tests.exe`.

## How to play

Cells are numbered like a phone keypad:

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

Type the number of an empty cell and press Enter.

## Project structure

```
include/            header files (.h)
  Board.h
  Player.h          abstract base class
  HumanPlayer.h
  ComputerPlayer.h
  Strategy.h        interface
  Strategies.h      RandomStrategy, MediumStrategy, MinimaxStrategy
  Game.h
src/                implementation files (.cpp) and main.cpp
tests/tests.cpp     test cases
docs/UML.md         UML class diagram
docs/Minimax.md     explanation of the Minimax algorithm
```

## Class design

| Class | Responsibility |
|---|---|
| `Board` | 3x3 grid; places marks, checks for winner or draw, resets |
| `Player` (abstract) | Common interface with `chooseMove(board)` and a symbol |
| `HumanPlayer` | Gets the move from user input |
| `ComputerPlayer` | Selects a move using a strategy |
| `Strategy` (interface) | Defines how the computer picks a move |
| `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy` | Concrete difficulty levels |
| `Game` | Runs the game loop, alternates turns, reports results |

Full UML diagram: [docs/UML.md](docs/UML.md)

## OOP concepts demonstrated

- **Polymorphism**: `Game` holds two `Player` pointers and calls
  `chooseMove()` without knowing whether the player is a human or the computer.
- **Inheritance and interfaces**: `HumanPlayer` and `ComputerPlayer` inherit
  from the abstract `Player`; three classes implement the `Strategy` interface.
- **Strategy pattern**: difficulty is a `Strategy` object inside
  `ComputerPlayer`. `setStrategy()` changes it without modifying
  `ComputerPlayer`.
- **Encapsulation**: the board's cells are private. They change only through
  `placeMark()`, which rejects out-of-range cells, occupied cells, invalid
  symbols and moves after the game has ended.
- **Abstraction**: `Game` works only with `Player` and `Board` public methods.

## Minimax

See [docs/Minimax.md](docs/Minimax.md).

## Tests

`tests/tests.cpp` covers:

- All 8 winning lines (3 rows, 3 columns, 2 diagonals) for both X and O
- A win on the 9th move (full board that is a win, not a draw)
- Several draw boards
- Boards where the game is not over yet
- Invalid moves (out of range, occupied cell, bad symbol, move after a win)
- Easy picks only empty cells
- Medium wins when possible and blocks the opponent
- Minimax takes a win and blocks
- Minimax never loses against **every possible** opponent move sequence
- Swapping a computer's strategy at runtime
- Human input validation (letters, out of range, taken cell)
- Full rounds through `Game`: a win, a draw, score tracking and reset
- Hard vs Hard always ends in a draw

Result: **150 checks passed, 0 failed**.

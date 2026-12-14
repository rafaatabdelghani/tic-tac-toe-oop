# UML Class Diagram

GitHub draws this diagram automatically.

```mermaid
classDiagram
    direction TB

    class Board {
        -array~char,9~ cells_
        +placeMark(cell, mark) bool
        +reset() void
        +getCell(cell) char
        +isCellEmpty(cell) bool
        +availableMoves() vector~int~
        +winner() char
        +isFull() bool
        +isDraw() bool
        +isGameOver() bool
        +print(out) void
    }

    class Player {
        <<abstract>>
        #string name_
        #char symbol_
        +chooseMove(board)* int
        +getSymbol() char
        +getName() string
    }

    class HumanPlayer {
        -istream& in_
        -ostream& out_
        +chooseMove(board) int
    }

    class ComputerPlayer {
        -unique_ptr~Strategy~ strategy_
        +chooseMove(board) int
        +setStrategy(strategy) void
        +strategyName() string
    }

    class Strategy {
        <<interface>>
        +pickMove(board, mySymbol)* int
        +name()* string
    }

    class RandomStrategy {
        -mt19937 rng_
        +pickMove(board, mySymbol) int
    }

    class MediumStrategy {
        -RandomStrategy fallback_
        +pickMove(board, mySymbol) int
        +findWinningMove(board, symbol)$ int
    }

    class MinimaxStrategy {
        +pickMove(board, mySymbol) int
        -minimax(board, me, turn, depth) int
    }

    class Game {
        -Board board_
        -unique_ptr~Player~ players_[2]
        -Score score_
        +playRound() char
        +resetScore() void
        +getScore() Score
        +printScore() void
    }

    class Score {
        +int xWins
        +int oWins
        +int draws
    }

    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    Strategy <|.. RandomStrategy
    Strategy <|.. MediumStrategy
    Strategy <|.. MinimaxStrategy
    ComputerPlayer o-- Strategy : uses
    MediumStrategy *-- RandomStrategy : fallback
    Game *-- Board
    Game *-- "2" Player
    Game *-- Score
    Player ..> Board : reads
    Strategy ..> Board : reads
```

## Relationships

| Relationship | Meaning |
|---|---|
| `Player <|-- HumanPlayer` | Inheritance: HumanPlayer **is a** Player |
| `Strategy <|.. MinimaxStrategy` | Implements an interface |
| `ComputerPlayer o-- Strategy` | A ComputerPlayer **has a** Strategy that can be swapped |
| `Game *-- Board` | Composition: the Game owns its Board |

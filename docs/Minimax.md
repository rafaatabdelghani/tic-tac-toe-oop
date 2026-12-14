# The Minimax Algorithm (Hard difficulty)

## Idea

Tic-Tac-Toe is a small game: there are at most 9! = 362,880 move orders,
so the computer can look at **every possible future** and pick the best move.

Minimax assumes two players:

- **MAX** = the computer. It wants the highest score.
- **MIN** = the opponent. It plays perfectly and wants the lowest score.

The computer chooses the move that gives the best result **assuming the
opponent also plays its best**.

## Scoring a finished board

| Result | Score |
|---|---|
| Computer wins | `+10 - depth` |
| Opponent wins | `depth - 10` |
| Draw | `0` |

`depth` = how many moves from now the game ended. Subtracting it makes the
computer prefer **fast wins** and **slow losses**. Without it, the computer
might play a move that also wins but takes longer, which looks strange.

## Steps

```
minimax(board, turn, depth):
    if computer won:   return 10 - depth
    if opponent won:   return depth - 10
    if board is full:  return 0

    if turn == computer:          // MAX
        best = -infinity
        for each empty cell:
            try the move
            best = max(best, minimax(next board, opponent, depth + 1))
    else:                         // MIN
        best = +infinity
        for each empty cell:
            try the move
            best = min(best, minimax(next board, computer, depth + 1))
    return best
```

`pickMove()` tries every empty cell, runs `minimax` on the result, and
returns the cell with the highest score.

## Small example

Computer is `O`, it is O's turn:

```
 O | O | 3
---+---+---
 X | X | 6
---+---+---
 7 | 8 | 9
```

- Cell 3 → O wins immediately → score `10 - 1 = 9` (best)
- Cell 6 → blocks X, but no immediate win → lower score
- Any other cell → X plays 6 and wins → negative score

So Minimax picks **cell 3**.

## Why it is unbeatable

Minimax checks every reply the opponent could make, so it always knows the
worst case of each move. Tic-Tac-Toe is a draw with perfect play, so the
best the opponent can get against Minimax is a draw.

The test `Minimax is unbeatable` in `tests/tests.cpp` proves this: it plays
**every possible sequence** of opponent moves against the computer (both when
the computer starts and when it plays second) and checks that the computer
never loses.

## Code

See `MinimaxStrategy::minimax` and `MinimaxStrategy::pickMove` in
[`src/Strategies.cpp`](../src/Strategies.cpp).

## Complexity

- Time: O(b^d), where b is the number of empty cells and d is the depth. In
  the worst case (empty board) this is about 550,000 positions, which takes
  well under a second.
- Space: O(d), at most 9 levels of recursion.

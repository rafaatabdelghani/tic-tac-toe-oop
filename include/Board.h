#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <ostream>
#include <vector>

// 3x3 Tic-Tac-Toe board.
// Encapsulation: the grid can only be changed through placeMark() and reset(),
// both of which validate their input.
class Board {
public:
    static constexpr char EMPTY = ' ';
    static constexpr int SIZE = 9;

    Board();

    // Places `mark` ('X' or 'O') on cell 0..8. Returns false if the move is invalid.
    bool placeMark(int cell, char mark);
    void reset();

    char getCell(int cell) const;
    bool isCellEmpty(int cell) const;
    std::vector<int> availableMoves() const;

    // Returns 'X' or 'O' if someone has three in a row, otherwise Board::EMPTY.
    char winner() const;
    bool isFull() const;
    bool isDraw() const;      // full board and no winner
    bool isGameOver() const;  // winner or draw

    void print(std::ostream& out) const;

    // The 8 winning lines (3 rows, 3 columns, 2 diagonals).
    static const std::array<std::array<int, 3>, 8> LINES;

private:
    std::array<char, SIZE> cells_;
};

#endif

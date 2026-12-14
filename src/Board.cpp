#include "Board.h"

const std::array<std::array<int, 3>, 8> Board::LINES = {{
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // rows
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // columns
    {0, 4, 8}, {2, 4, 6}              // diagonals
}};

Board::Board() { reset(); }

bool Board::placeMark(int cell, char mark) {
    if (cell < 0 || cell >= SIZE) return false;
    if (mark != 'X' && mark != 'O') return false;
    if (cells_[cell] != EMPTY) return false;
    if (isGameOver()) return false;
    cells_[cell] = mark;
    return true;
}

void Board::reset() { cells_.fill(EMPTY); }

char Board::getCell(int cell) const {
    if (cell < 0 || cell >= SIZE) return EMPTY;
    return cells_[cell];
}

bool Board::isCellEmpty(int cell) const {
    return cell >= 0 && cell < SIZE && cells_[cell] == EMPTY;
}

std::vector<int> Board::availableMoves() const {
    std::vector<int> moves;
    for (int i = 0; i < SIZE; ++i)
        if (cells_[i] == EMPTY) moves.push_back(i);
    return moves;
}

char Board::winner() const {
    for (const auto& line : LINES) {
        char a = cells_[line[0]];
        if (a != EMPTY && a == cells_[line[1]] && a == cells_[line[2]]) return a;
    }
    return EMPTY;
}

bool Board::isFull() const {
    for (char c : cells_)
        if (c == EMPTY) return false;
    return true;
}

bool Board::isDraw() const { return isFull() && winner() == EMPTY; }

bool Board::isGameOver() const { return winner() != EMPTY || isFull(); }

void Board::print(std::ostream& out) const {
    out << '\n';
    for (int r = 0; r < 3; ++r) {
        out << ' ';
        for (int c = 0; c < 3; ++c) {
            int i = r * 3 + c;
            // Empty cells show their number (1..9) to help the player choose.
            char shown = cells_[i] == EMPTY ? static_cast<char>('1' + i) : cells_[i];
            out << ' ' << shown << ' ';
            if (c < 2) out << '|';
        }
        out << '\n';
        if (r < 2) out << " ---+---+---\n";
    }
    out << '\n';
}

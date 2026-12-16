#include "Board.hpp"

#include <string>

namespace ttt {

Board::Board() noexcept { reset(); }

PlaceResult Board::placeMark(int row, int col, Symbol symbol) {
    if (!inBounds(row, col)) {
        return PlaceResult::OutOfBounds;
    }
    if (grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != Cell::Empty) {
        return PlaceResult::Occupied;
    }
    if (checkWinner().has_value()) {
        return PlaceResult::GameOver;
    }
    grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = toCell(symbol);
    ++moveCount_;
    return PlaceResult::Ok;
}

Cell Board::getCell(int row, int col) const {
    if (!inBounds(row, col)) {
        throw std::out_of_range("Board::getCell: (" + std::to_string(row) + ", " +
                                std::to_string(col) + ") is outside the 3x3 grid");
    }
    return grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
}

bool Board::isEmpty(int row, int col) const noexcept {
    return inBounds(row, col) &&
           grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == Cell::Empty;
}

bool Board::isValidMove(int row, int col) const noexcept {
    return isEmpty(row, col) && !checkWinner().has_value();
}

const std::array<Board::Line, 8>& Board::winningLines() noexcept {
    static constexpr std::array<Line, 8> kLines{{
        {{{0, 0}, {0, 1}, {0, 2}}},  // rows
        {{{1, 0}, {1, 1}, {1, 2}}},
        {{{2, 0}, {2, 1}, {2, 2}}},
        {{{0, 0}, {1, 0}, {2, 0}}},  // columns
        {{{0, 1}, {1, 1}, {2, 1}}},
        {{{0, 2}, {1, 2}, {2, 2}}},
        {{{0, 0}, {1, 1}, {2, 2}}},  // main diagonal
        {{{0, 2}, {1, 1}, {2, 0}}},  // anti-diagonal
    }};
    return kLines;
}

std::optional<Board::WinInfo> Board::checkWinner() const noexcept {
    for (const Line& line : winningLines()) {
        const auto at = [this](const Move& m) {
            return grid_[static_cast<std::size_t>(m.row)][static_cast<std::size_t>(m.col)];
        };
        const Cell first = at(line[0]);
        if (first != Cell::Empty && first == at(line[1]) && first == at(line[2])) {
            return WinInfo{first == Cell::X ? Symbol::X : Symbol::O, line};
        }
    }
    return std::nullopt;
}

bool Board::isDraw() const noexcept { return isFull() && !checkWinner().has_value(); }

GameStatus Board::status() const noexcept {
    if (const auto win = checkWinner()) {
        return winStatusFor(win->winner);
    }
    return isFull() ? GameStatus::Draw : GameStatus::InProgress;
}

std::vector<Move> Board::availableMoves() const {
    std::vector<Move> moves;
    if (checkWinner().has_value()) {
        return moves;
    }
    moves.reserve(static_cast<std::size_t>(kCells - moveCount_));
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c) {
            if (grid_[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == Cell::Empty) {
                moves.push_back({r, c});
            }
        }
    }
    return moves;
}

void Board::reset() noexcept {
    for (Row& row : grid_) {
        row.fill(Cell::Empty);
    }
    moveCount_ = 0;
}

}  // namespace ttt

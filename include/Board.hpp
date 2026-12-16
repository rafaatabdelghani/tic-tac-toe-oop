#pragma once
// Board: an encapsulated 3x3 grid. All mutation goes through validated methods.

#include <array>
#include <optional>
#include <vector>

#include "Types.hpp"

namespace ttt {

/// Outcome of an attempt to place a mark.
enum class PlaceResult : std::uint8_t { Ok, OutOfBounds, Occupied, GameOver };

class Board {
public:
    static constexpr int kSize = 3;
    static constexpr int kCells = kSize * kSize;

    using Row = std::array<Cell, kSize>;
    using Grid = std::array<Row, kSize>;
    using Line = std::array<Move, kSize>;

    /// Winner plus the three coordinates that form the winning line.
    struct WinInfo {
        Symbol winner;
        Line line;
    };

    Board() noexcept;

    /// Places `symbol` at (row, col) after validating bounds, occupancy and
    /// that the game is not already decided. The board is unchanged unless Ok.
    [[nodiscard]] PlaceResult placeMark(int row, int col, Symbol symbol);
    [[nodiscard]] PlaceResult placeMark(const Move& move, Symbol symbol) {
        return placeMark(move.row, move.col, symbol);
    }

    /// Throws std::out_of_range for coordinates outside the grid.
    [[nodiscard]] Cell getCell(int row, int col) const;

    /// Read-only view and an independent copy of the grid.
    [[nodiscard]] const Grid& grid() const noexcept { return grid_; }
    [[nodiscard]] Grid snapshot() const noexcept { return grid_; }

    [[nodiscard]] static constexpr bool inBounds(int row, int col) noexcept {
        return row >= 0 && row < kSize && col >= 0 && col < kSize;
    }
    [[nodiscard]] bool isEmpty(int row, int col) const noexcept;
    /// True when the move is in bounds, the cell is empty and nobody has won.
    [[nodiscard]] bool isValidMove(int row, int col) const noexcept;
    [[nodiscard]] bool isValidMove(const Move& m) const noexcept { return isValidMove(m.row, m.col); }

    [[nodiscard]] std::optional<WinInfo> checkWinner() const noexcept;
    [[nodiscard]] bool isFull() const noexcept { return moveCount_ == kCells; }
    /// Full board with no winner.
    [[nodiscard]] bool isDraw() const noexcept;
    [[nodiscard]] GameStatus status() const noexcept;

    /// Legal moves in row-major order (empty when the game is over).
    [[nodiscard]] std::vector<Move> availableMoves() const;
    [[nodiscard]] int moveCount() const noexcept { return moveCount_; }

    void reset() noexcept;

    /// The 8 lines that win: 3 rows, 3 columns, 2 diagonals.
    [[nodiscard]] static const std::array<Line, 8>& winningLines() noexcept;

    friend bool operator==(const Board& a, const Board& b) noexcept { return a.grid_ == b.grid_; }

private:
    Grid grid_{};
    int moveCount_{0};
};

}  // namespace ttt

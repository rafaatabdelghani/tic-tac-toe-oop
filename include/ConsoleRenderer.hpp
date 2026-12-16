#pragma once
// ConsoleRenderer: all ANSI drawing lives here (Game decides *what*, this decides *how*).

#include <iosfwd>
#include <string_view>

#include "Board.hpp"
#include "Scoreboard.hpp"

namespace ttt {

class ConsoleRenderer {
public:
    explicit ConsoleRenderer(std::ostream& out) : out_(out) {}

    void renderTitle() const;
    /// Draws the grid; empty cells show their 1-9 number, a winning line is highlighted.
    void renderBoard(const Board& board) const;
    void renderScores(const Scoreboard& scores, std::string_view label1,
                      std::string_view label2) const;
    void renderRule() const;

private:
    std::ostream& out_;
};

}  // namespace ttt

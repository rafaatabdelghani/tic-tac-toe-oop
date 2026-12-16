#include "ConsoleRenderer.hpp"

#include <algorithm>
#include <ostream>
#include <string>

#include "Console.hpp"

namespace ttt {

using namespace console;

void ConsoleRenderer::renderTitle() const {
    out_ << '\n'
         << paint("  ╔═══════════════════════════╗", ansi::kCyan) << '\n'
         << paint("  ║   T I C - T A C - T O E   ║", ansi::kCyan) << '\n'
         << paint("  ╚═══════════════════════════╝", ansi::kCyan) << '\n';
}

void ConsoleRenderer::renderRule() const {
    out_ << dim("  ─────────────────────────────") << '\n';
}

void ConsoleRenderer::renderBoard(const Board& board) const {
    const auto win = board.checkWinner();
    const auto onWinLine = [&](int r, int c) {
        return win && std::any_of(win->line.begin(), win->line.end(),
                                  [&](const Move& m) { return m.row == r && m.col == c; });
    };

    out_ << '\n' << dim("        1   2   3") << '\n';
    for (int r = 0; r < Board::kSize; ++r) {
        out_ << "    " << dim(std::to_string(r + 1)) << "  ";
        for (int c = 0; c < Board::kSize; ++c) {
            const Cell cell = board.getCell(r, c);
            std::string text;
            if (cell == Cell::Empty) {
                text = dim(std::to_string(r * Board::kSize + c + 1));
            } else if (onWinLine(r, c)) {
                text = paint(std::string(1, toChar(cell)), ansi::kWinHighlight);
            } else {
                text = bold(symbol(toSymbol(cell)));
            }
            out_ << ' ' << text << ' ';
            if (c < Board::kSize - 1) {
                out_ << dim("│");
            }
        }
        out_ << '\n';
        if (r < Board::kSize - 1) {
            out_ << "       " << dim("───┼───┼───") << '\n';
        }
    }
    out_ << '\n';
}

void ConsoleRenderer::renderScores(const Scoreboard& scores, std::string_view label1,
                                   std::string_view label2) const {
    out_ << "  " << bold("Score") << "  " << label1 << ": " << accent(std::to_string(scores.player1Wins))
         << "   " << label2 << ": " << accent(std::to_string(scores.player2Wins))
         << "   Draws: " << accent(std::to_string(scores.draws)) << '\n';
}

}  // namespace ttt

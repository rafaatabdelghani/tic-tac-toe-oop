#include "HumanPlayer.h"

#include <limits>
#include <stdexcept>

HumanPlayer::HumanPlayer(std::string name, char symbol, std::istream& in, std::ostream& out)
    : Player(std::move(name), symbol), in_(in), out_(out) {}

int HumanPlayer::chooseMove(const Board& board) {
    while (true) {
        out_ << name_ << " (" << symbol_ << "), choose a cell 1-9: ";
        int choice;
        if (!(in_ >> choice)) {
            if (in_.eof()) throw std::runtime_error("Input ended");
            in_.clear();
            in_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            out_ << "Please enter a number.\n";
            continue;
        }
        int cell = choice - 1;
        if (cell < 0 || cell >= Board::SIZE) {
            out_ << "Number must be between 1 and 9.\n";
        } else if (!board.isCellEmpty(cell)) {
            out_ << "That cell is already taken.\n";
        } else {
            return cell;
        }
    }
}

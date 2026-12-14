#ifndef STRATEGY_H
#define STRATEGY_H

#include <string>
#include "Board.h"

// Interface (pure abstract class): how the computer picks a move.
// Strategy pattern: ComputerPlayer can switch difficulty without being modified.
class Strategy {
public:
    virtual ~Strategy() = default;
    virtual int pickMove(const Board& board, char mySymbol) = 0;
    virtual std::string name() const = 0;
};

#endif

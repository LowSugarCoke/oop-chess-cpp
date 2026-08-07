#include "King.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

bool King::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    
    if (rDiff > 1 || cDiff > 1) return false; // Max 1 square in any direction
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

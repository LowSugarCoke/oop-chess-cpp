#include "Knight.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

bool Knight::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    
    bool isLMove = (rDiff == 1 && cDiff == 2) || (rDiff == 2 && cDiff == 1);
    if (!isLMove) return false;
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

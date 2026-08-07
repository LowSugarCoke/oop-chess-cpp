#include "Bishop.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

bool Bishop::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    if (rDiff != cDiff) return false; // Must be diagonal
    
    int dRow = (end.row - start.row) > 0 ? 1 : -1;
    int dCol = (end.col - start.col) > 0 ? 1 : -1;
    
    int r = start.row + dRow;
    int c = start.col + dCol;
    while (r != end.row && c != end.col) {
        if (board.getPiece({r, c}) != nullptr) {
            return false; // Path obstructed
        }
        r += dRow;
        c += dCol;
    }
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

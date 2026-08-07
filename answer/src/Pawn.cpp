#include "Pawn.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

bool Pawn::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = end.row - start.row;
    int cDiff = std::abs(end.col - start.col);
    
    // Check direction
    if (color == Color::White) {
        if (rDiff <= 0) return false; // White pawn must move up
    } else {
        if (rDiff >= 0) return false; // Black pawn must move down
    }
    
    int absRDiff = std::abs(rDiff);
    
    // Straight move (non-capturing)
    if (cDiff == 0) {
        if (board.getPiece(end) != nullptr) return false; // Destination must be empty
        
        if (absRDiff == 1) {
            return true;
        } else if (absRDiff == 2) {
            // Must be starting row
            if (color == Color::White && start.row != 1) return false;
            if (color == Color::Black && start.row != 6) return false;
            
            // Middle square must be empty
            int midRow = start.row + (rDiff / 2);
            if (board.getPiece({midRow, start.col}) != nullptr) return false;
            
            return true;
        }
        return false;
    }
    // Diagonal move (capturing)
    else if (cDiff == 1) {
        if (absRDiff != 1) return false; // Diagonal capture is strictly 1 row away
        
        auto target = board.getPiece(end);
        if (target == nullptr) return false; // Must have a piece to capture
        if (target->getColor() == getColor()) return false; // Cannot capture own piece
        
        return true;
    }
    
    return false;
}

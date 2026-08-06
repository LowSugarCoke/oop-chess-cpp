#include "Piece.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

// ==================== Bishop Implementation ====================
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

// ==================== Queen Implementation ====================
bool Queen::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    
    bool isDiagonal = (rDiff == cDiff);
    bool isStraight = (start.row == end.row || start.col == end.col);
    
    if (!isDiagonal && !isStraight) return false;
    
    int dRow = (end.row - start.row) == 0 ? 0 : ((end.row - start.row) > 0 ? 1 : -1);
    int dCol = (end.col - start.col) == 0 ? 0 : ((end.col - start.col) > 0 ? 1 : -1);
    
    int r = start.row + dRow;
    int c = start.col + dCol;
    while (r != end.row || c != end.col) {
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

// ==================== King Implementation ====================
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

// ==================== Pawn Implementation (Answer) ====================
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

// ==================== Rook Implementation (Answer) ====================
bool Rook::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    bool isStraight = (start.row == end.row || start.col == end.col);
    if (!isStraight) return false;
    
    int dRow = (end.row - start.row) == 0 ? 0 : ((end.row - start.row) > 0 ? 1 : -1);
    int dCol = (end.col - start.col) == 0 ? 0 : ((end.col - start.col) > 0 ? 1 : -1);
    
    int r = start.row + dRow;
    int c = start.col + dCol;
    while (r != end.row || c != end.col) {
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

// ==================== Knight Implementation (Answer) ====================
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

#ifndef KING_H
#define KING_H

#include "Piece.h"

class King : public Piece {
public:
    King(Color color) : Piece(color, PieceType::King) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♔" : "♚";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // KING_H

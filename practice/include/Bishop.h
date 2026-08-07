#ifndef BISHOP_H
#define BISHOP_H

#include "Piece.h"

class Bishop : public Piece {
public:
    Bishop(Color color) : Piece(color, PieceType::Bishop) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♗" : "♝";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // BISHOP_H

#ifndef ROOK_H
#define ROOK_H

#include "Piece.h"

class Rook : public Piece {
public:
    Rook(Color color) : Piece(color, PieceType::Rook) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♖" : "♜";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // ROOK_H

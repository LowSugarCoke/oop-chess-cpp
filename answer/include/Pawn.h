#ifndef PAWN_H
#define PAWN_H

#include "Piece.h"

class Pawn : public Piece {
public:
    Pawn(Color color) : Piece(color, PieceType::Pawn) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♙" : "♟";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // PAWN_H

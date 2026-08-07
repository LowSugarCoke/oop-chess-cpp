#ifndef KNIGHT_H
#define KNIGHT_H

#include "Piece.h"

class Knight : public Piece {
public:
    Knight(Color color) : Piece(color, PieceType::Knight) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♘" : "♞";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // KNIGHT_H

#ifndef QUEEN_H
#define QUEEN_H

#include "Piece.h"

class Queen : public Piece {
public:
    Queen(Color color) : Piece(color, PieceType::Queen) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♕" : "♛";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // QUEEN_H

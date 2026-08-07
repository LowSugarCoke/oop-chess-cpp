#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <memory>

enum class Color { White, Black };
enum class PieceType { Pawn, Rook, Knight, Bishop, Queen, King };

struct Position {
    int row;
    int col;

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

class Board; // Forward declaration

class Piece {
protected:
    Color color;
    PieceType type;

public:
    Piece(Color color, PieceType type) : color(color), type(type) {}
    virtual ~Piece() = default;

    Color getColor() const { return color; }
    PieceType getType() const { return type; }

    virtual std::string getSymbol() const = 0;
    virtual bool isValidMove(Position start, Position end, const Board& board) const = 0;
};

#endif // PIECE_H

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

// Derived Piece classes:
class Pawn : public Piece {
public:
    Pawn(Color color) : Piece(color, PieceType::Pawn) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♙" : "♟";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

class Rook : public Piece {
public:
    Rook(Color color) : Piece(color, PieceType::Rook) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♖" : "♜";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

class Knight : public Piece {
public:
    Knight(Color color) : Piece(color, PieceType::Knight) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♘" : "♞";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

class Bishop : public Piece {
public:
    Bishop(Color color) : Piece(color, PieceType::Bishop) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♗" : "♝";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

class Queen : public Piece {
public:
    Queen(Color color) : Piece(color, PieceType::Queen) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♕" : "♛";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

class King : public Piece {
public:
    King(Color color) : Piece(color, PieceType::King) {}
    std::string getSymbol() const override {
        return color == Color::White ? "♔" : "♚";
    }
    bool isValidMove(Position start, Position end, const Board& board) const override;
};

#endif // PIECE_H

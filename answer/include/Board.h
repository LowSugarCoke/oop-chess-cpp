#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include "Piece.h"

class Board {
private:
    std::vector<std::vector<std::shared_ptr<Piece>>> grid;
    Color turn;
    bool isGameOver;
    Color winner; // Only valid if isGameOver is true
    bool hasWinner; // true if someone won, false if draw or in progress

public:
    Board();
    void initialize();

    std::shared_ptr<Piece> getPiece(Position pos) const;
    bool isOutOfBounds(Position pos) const;
    bool movePiece(Position from, Position to);

    Color getTurn() const { return turn; }
    bool getIsGameOver() const { return isGameOver; }
    bool getHasWinner() const { return hasWinner; }
    Color getWinner() const { return winner; }
    
    // For unit tests and JSON serialization
    const std::vector<std::vector<std::shared_ptr<Piece>>>& getGrid() const { return grid; }
};

#endif // BOARD_H

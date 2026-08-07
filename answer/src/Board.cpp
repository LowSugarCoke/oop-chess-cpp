#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <stdexcept>

Board::Board() : grid(8, std::vector<std::shared_ptr<Piece>>(8, nullptr)), turn(Color::White), isGameOver(false), winner(Color::White), hasWinner(false) {
    initialize();
}

void Board::initialize() {
    grid = std::vector<std::vector<std::shared_ptr<Piece>>>(8, std::vector<std::shared_ptr<Piece>>(8, nullptr));
    turn = Color::White;
    isGameOver = false;
    hasWinner = false;

    // Row 0: White major pieces
    grid[0][0] = std::make_shared<Rook>(Color::White);
    grid[0][1] = std::make_shared<Knight>(Color::White);
    grid[0][2] = std::make_shared<Bishop>(Color::White);
    grid[0][3] = std::make_shared<Queen>(Color::White);
    grid[0][4] = std::make_shared<King>(Color::White);
    grid[0][5] = std::make_shared<Bishop>(Color::White);
    grid[0][6] = std::make_shared<Knight>(Color::White);
    grid[0][7] = std::make_shared<Rook>(Color::White);

    // Row 1: White pawns
    for (int col = 0; col < 8; ++col) {
        grid[1][col] = std::make_shared<Pawn>(Color::White);
    }

    // Row 6: Black pawns
    for (int col = 0; col < 8; ++col) {
        grid[6][col] = std::make_shared<Pawn>(Color::Black);
    }

    // Row 7: Black major pieces
    grid[7][0] = std::make_shared<Rook>(Color::Black);
    grid[7][1] = std::make_shared<Knight>(Color::Black);
    grid[7][2] = std::make_shared<Bishop>(Color::Black);
    grid[7][3] = std::make_shared<Queen>(Color::Black);
    grid[7][4] = std::make_shared<King>(Color::Black);
    grid[7][5] = std::make_shared<Bishop>(Color::Black);
    grid[7][6] = std::make_shared<Knight>(Color::Black);
    grid[7][7] = std::make_shared<Rook>(Color::Black);
}

std::shared_ptr<Piece> Board::getPiece(Position pos) const {
    if (isOutOfBounds(pos)) {
        throw std::out_of_range("Position out of bounds");
    }
    return grid[pos.row][pos.col];
}

bool Board::isOutOfBounds(Position pos) const {
    return pos.row < 0 || pos.row >= 8 || pos.col < 0 || pos.col >= 8;
}

bool Board::movePiece(Position from, Position to) {
    if (isGameOver) {
        throw std::runtime_error("Game is already over");
    }
    if (isOutOfBounds(from) || isOutOfBounds(to)) {
        throw std::out_of_range("Position out of bounds");
    }

    auto piece = getPiece(from);
    if (piece == nullptr) {
        throw std::invalid_argument("No piece at starting position");
    }
    if (piece->getColor() != turn) {
        throw std::invalid_argument("It is not this player's turn");
    }

    // Delegate legality check to piece
    if (!piece->isValidMove(from, to, *this)) {
        return false;
    }

    auto target = getPiece(to);

    // Perform capture of King check
    if (target != nullptr && target->getType() == PieceType::King) {
        isGameOver = true;
        hasWinner = true;
        winner = turn;
    }

    // Perform move
    grid[to.row][to.col] = grid[from.row][from.col];
    grid[from.row][from.col] = nullptr;

    // Switch turns if game is not over
    if (!isGameOver) {
        turn = (turn == Color::White) ? Color::Black : Color::White;
    }

    return true;
}

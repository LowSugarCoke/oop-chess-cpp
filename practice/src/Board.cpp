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
    // 【任務四：實作 getPiece 取得指定位置之棋子】
    // 1. 檢查輸入位置 pos 是否越界（可以調用 isOutOfBounds）。
    // 2. 若越界，拋出 std::out_of_range 例外。
    // 3. 若無越界，回傳 grid 陣列在該 pos.row 與 pos.col 處的 shared_ptr。

    // // 步驟 1: 檢查是否越界。若是，拋出 std::out_of_range("Position out of bounds")。
    
    // // 步驟 2: 回傳該位置的棋子。
    return nullptr;
}

bool Board::isOutOfBounds(Position pos) const {
    // 【任務五：實作邊界檢查 isOutOfBounds】
    // 棋盤大小固定為 8x8，row 範圍是 0-7，col 範圍是 0-7。
    // 回傳 true 表示越界，false 表示在棋盤內。

    // // 步驟 1: 檢查 row 與 col 是否小於 0 或大於等於 8。
    return false;
}

bool Board::movePiece(Position from, Position to) {
    // 【任務六：實作核心棋步移動控制 movePiece】
    // 本方法負責統籌棋子移動：
    // 1. 驗證遊戲狀態是否已結束、位置是否越界。
    // 2. 驗證起點是否有棋子、是否符合目前玩家的回合（turn）。
    // 3. 調用棋子的 isValidMove 判斷該棋子是否支援此移動軌跡。
    // 4. 判斷吃子邏輯（若吃掉的是國王 King，則遊戲結束）。
    // 5. 更新 grid 棋盤狀態並輪替 turn 回合。

    // // 步驟 1: 基本驗證。
    // - 若遊戲已結束 (isGameOver)，拋出 std::runtime_error("Game is already over") 例外。
    // - 若 from 或 to 越界，拋出 std::out_of_range("Position out of bounds") 例外。

    // // 步驟 2: 棋子存在與回合驗證。
    // - 取得起點 from 的棋子。若為空，拋出 std::invalid_argument("No piece at starting position")。
    // - 檢查該棋子顏色是否符合目前輪替 turn。若非，拋出 std::invalid_argument("It is not this player's turn")。

    // // 步驟 3: 行棋合法性驗證。
    // - 調用該棋子的 isValidMove(from, to, *this)。若回傳 false，則 movePiece 回傳 false 表示失敗。

    // // 步驟 4: 吃子與勝負判定。
    // - 取得終點 to 的棋子。
    // - 若終點棋子不為空，且該棋子類型是 PieceType::King，表示國王被吃：
    //   - 設定 isGameOver = true
    //   - 設定 hasWinner = true
    //   - 設定 winner = 目前的 turn

    // // 步驟 5: 實際更新棋盤陣列狀態。
    // - 將 to 位置的格子設定為原本 from 位置的棋子。
    // - 將 from 位置的格子清空為 nullptr。

    // // 步驟 6: 回合輪替。
    // - 若遊戲尚未結束 (!isGameOver)，將 turn 輪替（白換黑，黑換白）。

    // // 步驟 7: 行棋成功，回傳 true。
    return false;
}

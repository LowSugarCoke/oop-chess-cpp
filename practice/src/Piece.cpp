#include "Piece.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

// ==================== Bishop Implementation ====================
bool Bishop::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    if (rDiff != cDiff) return false; // Must be diagonal
    
    int dRow = (end.row - start.row) > 0 ? 1 : -1;
    int dCol = (end.col - start.col) > 0 ? 1 : -1;
    
    int r = start.row + dRow;
    int c = start.col + dCol;
    while (r != end.row && c != end.col) {
        if (board.getPiece({r, c}) != nullptr) {
            return false; // Path obstructed
        }
        r += dRow;
        c += dCol;
    }
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

// ==================== Queen Implementation ====================
bool Queen::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    
    bool isDiagonal = (rDiff == cDiff);
    bool isStraight = (start.row == end.row || start.col == end.col);
    
    if (!isDiagonal && !isStraight) return false;
    
    int dRow = (end.row - start.row) == 0 ? 0 : ((end.row - start.row) > 0 ? 1 : -1);
    int dCol = (end.col - start.col) == 0 ? 0 : ((end.col - start.col) > 0 ? 1 : -1);
    
    int r = start.row + dRow;
    int c = start.col + dCol;
    while (r != end.row || c != end.col) {
        if (board.getPiece({r, c}) != nullptr) {
            return false; // Path obstructed
        }
        r += dRow;
        c += dCol;
    }
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

// ==================== King Implementation ====================
bool King::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    int rDiff = std::abs(end.row - start.row);
    int cDiff = std::abs(end.col - start.col);
    
    if (rDiff > 1 || cDiff > 1) return false; // Max 1 square in any direction
    
    auto target = board.getPiece(end);
    if (target != nullptr && target->getColor() == getColor()) {
        return false; // Cannot capture own color
    }
    
    return true;
}

// ==================== Pawn Implementation (Practice) ====================
bool Pawn::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    // 【任務一：實作士兵 (Pawn) 移動邏輯】
    // 士兵的移動規則非常獨特：
    // 1. 白兵只能往上移動（Row 增加，即 end.row > start.row），黑兵只能往下移動（Row 減少，即 end.row < start.row）。
    // 2. 直走（非吃子，Col 差為 0）：
    //    - 終點格子不能有任何棋子。
    //    - 可以走 1 格。
    //    - 也可以走 2 格（僅限於起始行：白兵為 row 1，黑兵為 row 6），且中間路徑格子也必須為空。
    // 3. 斜走（吃子，Col 差絕對值為 1）：
    //    - 必須剛好前進 1 行。
    //    - 終點格子必須有棋子，且其顏色必須與自己不同。

    // // 步驟 1: 檢查前進方向。若方向不對，立刻回傳 false。
    // 提示：透過 getColor() 取得本棋子顏色。
    
    // // 步驟 2: 計算行數差 (rDiff = end.row - start.row) 與列數差 (cDiff = abs(end.col - start.col))。
    
    // // 步驟 3: 若是直走 (cDiff == 0)：
    // //   - 檢查終點是否有棋子，若有則不合法。
    // //   - 若行數差絕對值為 1，這是合法移動。
    // //   - 若行數差絕對值為 2，檢查起始行與中間格 midRow 是否被阻擋。

    // // 步驟 4: 若是斜走 (cDiff == 1)：
    // //   - 行數差絕對值必須剛好為 1。
    // //   - 終點必須有敵方棋子。

    // // 步驟 5: 其他所有情況，皆回傳 false。
    return false;
}

// ==================== Rook Implementation (Practice) ====================
bool Rook::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    // 【任務二：實作城堡 (Rook) 移動邏輯】
    // 城堡的移動規則：
    // 1. 直線移動：必須在同一行（row 相同）或同一列（col 相同）。
    // 2. 路徑阻擋：起始點與終點之間的「所有格子」都不能有任何棋子。
    // 3. 終點檢查：終點不能有同色棋子（若為空或是敵方棋子則合法）。

    // // 步驟 1: 檢查是否為直線移動（行或列相同）。若非，回傳 false。
    
    // // 步驟 2: 檢查路徑阻擋。
    // 提示：
    // - 計算步長方向 dRow 與 dCol（每次 +1 或 -1）。
    // - 使用迴圈從 start + d 逐步前進到 end 之前（不包含 start 與 end），
    //   若中途 getPiece() 回傳非空，表示有棋子擋住，回傳 false。

    // // 步驟 3: 檢查終點。若終點有同色棋子，回傳 false。

    // // 步驟 4: 通過所有檢查，回傳 true。
    return false;
}

// ==================== Knight Implementation (Practice) ====================
bool Knight::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    // 【任務三：實作騎士 (Knight) 移動邏輯】
    // 騎士的移動規則（俗稱的日字形或 L 字形）：
    // 1. 行差與列差的絕對值必須是 (1, 2) 或 (2, 1)。
    // 2. 騎士可以「跳躍」其他棋子，因此不需要檢查路徑上的阻擋！
    // 3. 終點檢查：終點格子不能是同色的棋子。

    // // 步驟 1: 計算行差與列差的絕對值。

    // // 步驟 2: 檢查是否符合 L 型軌跡。若不符合，回傳 false。

    // // 步驟 3: 檢查終點。若終點有同色棋子，回傳 false。

    // // 步驟 4: 通過檢查，回傳 true。
    return false;
}

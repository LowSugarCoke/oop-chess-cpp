#include "Rook.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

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

#include "Knight.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

bool Knight::isValidMove(Position start, Position end, const Board& board) const {
    if (start == end) return false;
    
    // 【任務三：實作騎士 (Knight) 移動邏輯】
    // 騎士的移動規則（俗稱的日字形 or L 字形）：
    // 1. 行差與列差的絕對值必須是 (1, 2) 或 (2, 1)。
    // 2. 騎士可以「跳躍」其他棋子，因此不需要檢查路徑上的阻擋！
    // 3. 終點檢查：終點格子不能是同色的棋子。

    // // 步驟 1: 計算行差 rDiff 與列差 cDiff 的絕對值。
    
    // // 步驟 2: 檢查是否符合日字移動條件 ( (rDiff == 1 && cDiff == 2) || (rDiff == 2 && cDiff == 1) )。若不符合，回傳 false。

    // // 步驟 3: 檢查終點。若終點有同色棋子，回傳 false。

    // // 步驟 4: 通過檢查，回傳 true。
    return false;
}

#include "Pawn.h"
#include "Board.h"
#include <cmath>
#include <cstdlib>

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

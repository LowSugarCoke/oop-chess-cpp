#include "TestFramework.h"
#include "Piece.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Board.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

TEST_CASE("Piece - 基本屬性與符號測試") {
    Pawn wPawn(Color::White);
    Pawn bPawn(Color::Black);
    REQUIRE_EQ(wPawn.getSymbol(), "♙");
    REQUIRE_EQ(bPawn.getSymbol(), "♟");
    REQUIRE(wPawn.getColor() == Color::White);
    REQUIRE(bPawn.getColor() == Color::Black);
    REQUIRE(wPawn.getType() == PieceType::Pawn);

    Rook wRook(Color::White);
    Rook bRook(Color::Black);
    REQUIRE_EQ(wRook.getSymbol(), "♖");
    REQUIRE_EQ(bRook.getSymbol(), "♜");

    Knight wKnight(Color::White);
    Knight bKnight(Color::Black);
    REQUIRE_EQ(wKnight.getSymbol(), "♘");
    REQUIRE_EQ(bKnight.getSymbol(), "♞");
}

TEST_CASE("Board - 邊界與異常處理測試") {
    Board b;
    REQUIRE(!b.getIsGameOver());
    REQUIRE(!b.getHasWinner());
    REQUIRE(b.getTurn() == Color::White);

    // 測試 isOutOfBounds 邊界
    REQUIRE(b.isOutOfBounds({-1, 0}));
    REQUIRE(b.isOutOfBounds({8, 0}));
    REQUIRE(b.isOutOfBounds({0, -1}));
    REQUIRE(b.isOutOfBounds({0, 8}));
    REQUIRE(!b.isOutOfBounds({0, 0}));
    REQUIRE(!b.isOutOfBounds({7, 7}));

    // 測試 getPiece 異常處理
    bool caught1 = false;
    try {
        b.getPiece({-1, 0});
    } catch (const std::out_of_range&) {
        caught1 = true;
    }
    REQUIRE(caught1);

    // 測試 movePiece 異常處理 (無棋子或非該回合顏色)
    bool caught2 = false;
    try {
        b.movePiece({3, 3}, {4, 3}); // 起點沒有棋子
    } catch (const std::invalid_argument&) {
        caught2 = true;
    }
    REQUIRE(caught2);

    bool caught3 = false;
    try {
        b.movePiece({6, 0}, {5, 0}); // 黑棋子，但目前是白棋回合
    } catch (const std::invalid_argument&) {
        caught3 = true;
    }
    REQUIRE(caught3);
}

TEST_CASE("Pawn - 士兵直走與雙格移動測試") {
    Board b;
    // 取得白兵 (1, 3) 
    auto p = b.getPiece({1, 3});
    REQUIRE(p != nullptr);
    REQUIRE(p->getType() == PieceType::Pawn);

    // 1. 測試白兵走 1 格 (合法)
    REQUIRE(p->isValidMove({1, 3}, {2, 3}, b));

    // 2. 測試白兵首步走 2 格 (合法)
    REQUIRE(p->isValidMove({1, 3}, {3, 3}, b));

    // 3. 測試白兵後退 (非法)
    REQUIRE(!p->isValidMove({1, 3}, {0, 3}, b));

    // 4. 測試白兵走 3 格 (非法)
    REQUIRE(!p->isValidMove({1, 3}, {4, 3}, b));

    // 5. 測試白兵非首步走 2 格 (非法)
    Board b2;
    b2.movePiece({1, 3}, {2, 3}); // 白兵到 (2, 3)，此時回合變為黑棋
    auto pAt23 = b2.getPiece({2, 3});
    REQUIRE(pAt23 != nullptr);
    REQUIRE(!pAt23->isValidMove({2, 3}, {4, 3}, b2));
}

TEST_CASE("Pawn - 士兵斜向吃子與前方阻擋測試") {
    Board b;
    // 1. 搬移白兵與黑兵，製造對峙
    b.movePiece({1, 2}, {3, 2}); // 白兵到 (3, 2)
    b.movePiece({6, 3}, {4, 3}); // 黑兵到 (4, 3)
    
    auto wPawn = b.getPiece({3, 2});
    auto bPawn = b.getPiece({4, 3});
    REQUIRE(wPawn != nullptr);
    REQUIRE(bPawn != nullptr);

    // 白兵 (3, 2) 可以斜向吃掉 (4, 3) 的黑兵
    REQUIRE(wPawn->isValidMove({3, 2}, {4, 3}, b));

    // 白兵 (3, 2) 不能斜走無敵方棋子的 (4, 1)
    REQUIRE(!wPawn->isValidMove({3, 2}, {4, 1}, b));

    // 2. 測試前方被阻擋時無法直走
    Board bBlock;
    bBlock.movePiece({1, 3}, {3, 3}); // 白兵到 (3, 3)
    bBlock.movePiece({6, 3}, {4, 3}); // 黑兵到 (4, 3)，擋在白兵 (3, 3) 的正前方！
    
    auto wPawnBlocked = bBlock.getPiece({3, 3});
    REQUIRE(!wPawnBlocked->isValidMove({3, 3}, {4, 3}, bBlock));
}

TEST_CASE("Rook - 城堡直線移動與阻擋測試") {
    Board b;
    auto rook = b.getPiece({0, 0}); // 白城堡
    REQUIRE(rook != nullptr);
    REQUIRE(rook->getType() == PieceType::Rook);

    // 1. 起始狀態被自己的兵 (1, 0) 擋住，不能前進到 (2, 0)
    REQUIRE(!rook->isValidMove({0, 0}, {2, 0}, b));

    // 2. 測試無阻擋直線與橫向移動
    b.movePiece({1, 0}, {3, 0}); // 白兵走雙格到 (3, 0)
    b.movePiece({6, 7}, {5, 7}); // 黑走一步
    
    // 現在 row 2 col 0 是空的，Rook 可以走到 (2, 0)
    REQUIRE(rook->isValidMove({0, 0}, {2, 0}, b));
    b.movePiece({0, 0}, {2, 0}); // 移到 (2, 0)
    b.movePiece({5, 7}, {4, 7}); // 黑走一步

    // 現在 Rook 在 (2, 0)。整個 row 2 都是空的！所以 Rook 可以橫向走到 (2, 5)
    auto rookAt20 = b.getPiece({2, 0});
    REQUIRE(rookAt20->isValidMove({2, 0}, {2, 5}, b));

    // 城堡不能斜走
    REQUIRE(!rookAt20->isValidMove({2, 0}, {3, 1}, b));

    // 3. 測試阻擋與吃敵方棋子
    b.movePiece({2, 0}, {2, 5}); // 白 Rook 走到 (2, 5)
    b.movePiece({6, 5}, {4, 5}); // 黑兵走到 (4, 5)

    auto rAt25 = b.getPiece({2, 5});
    REQUIRE(rAt25->isValidMove({2, 5}, {4, 5}, b));

    // 但如果中間有阻擋，比如我們把黑方的另一個棋子移到中間 (3, 5)
    b.movePiece({1, 4}, {2, 4}); // 白走一步
    b.movePiece({4, 5}, {3, 5}); // 黑兵前進到 (3, 5)，擋在 Rook (2, 5) 和 目標 (4, 5) 之間
    
    REQUIRE(!rAt25->isValidMove({2, 5}, {4, 5}, b));
}

TEST_CASE("Knight - 騎士跳躍與日字移動測試") {
    Board b;
    auto knight = b.getPiece({0, 1}); // 白騎士
    REQUIRE(knight != nullptr);
    REQUIRE(knight->getType() == PieceType::Knight);

    REQUIRE(knight->isValidMove({0, 1}, {2, 2}, b));
    REQUIRE(knight->isValidMove({0, 1}, {2, 0}, b));
    REQUIRE(!knight->isValidMove({0, 1}, {2, 1}, b));
    REQUIRE(!knight->isValidMove({0, 1}, {1, 3}, b));
}

TEST_CASE("Board - 棋步移動與回合切換測試") {
    Board b;
    REQUIRE(b.getTurn() == Color::White);

    bool success = b.movePiece({1, 3}, {3, 3});
    REQUIRE(success);
    REQUIRE(b.getTurn() == Color::Black);

    bool success2 = b.movePiece({6, 3}, {4, 4});
    REQUIRE(!success2);
    REQUIRE(b.getTurn() == Color::Black);

    bool success3 = b.movePiece({6, 3}, {4, 3});
    REQUIRE(success3);
    REQUIRE(b.getTurn() == Color::White);
}

TEST_CASE("Board - 國王被吃與遊戲結束測試") {
    Board b;
    b.movePiece({1, 4}, {3, 4});
    b.movePiece({6, 4}, {4, 4});
    b.movePiece({0, 3}, {4, 7});
    b.movePiece({7, 6}, {5, 5});
    b.movePiece({4, 7}, {6, 5});
    b.movePiece({5, 5}, {4, 3});

    auto queen = b.getPiece({6, 5});
    REQUIRE(queen != nullptr);
    REQUIRE(queen->isValidMove({6, 5}, {7, 4}, b));

    b.movePiece({6, 5}, {7, 4});
    
    REQUIRE(b.getIsGameOver());
    REQUIRE(b.getHasWinner());
    REQUIRE(b.getWinner() == Color::White);
}

// JSON 逸出輔助函式
std::string escapeJSON(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '"') out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\b') out += "\\b";
        else if (c == '\f') out += "\\f";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else if (((unsigned char)c) < 32) {
            // ignore
        } else {
            out += c;
        }
    }
    return out;
}

int main() {
    const auto& testCases = TestRegistry::getInstance().getTestCases();
    int passed = 0;
    int failed = 0;

    std::stringstream testsJson;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];
        std::string status = "passed";
        std::string message = "";
        try {
            tc.run();
            passed++;
        } catch (const TestAssertionException& e) {
            status = "failed";
            message = e.what();
            failed++;
        } catch (const std::exception& e) {
            status = "failed";
            message = std::string("Unexpected exception: ") + e.what();
            failed++;
        } catch (...) {
            status = "failed";
            message = "Unknown exception thrown";
            failed++;
        }

        testsJson << "    {\n";
        testsJson << "      \"name\": \"" << escapeJSON(tc.name) << "\",\n";
        testsJson << "      \"status\": \"" << status << "\"";
        if (status == "failed") {
            testsJson << ",\n      \"message\": \"" << escapeJSON(message) << "\"";
        }
        testsJson << "\n    }";
        if (i + 1 < testCases.size()) {
            testsJson << ",";
        }
        testsJson << "\n";
    }

    std::cout << "{\n";
    std::cout << "  \"passed\": " << passed << ",\n";
    std::cout << "  \"failed\": " << failed << ",\n";
    std::cout << "  \"tests\": [\n" << testsJson.str() << "  ]\n";
    std::cout << "}\n";

    return failed == 0 ? 0 : 1;
}

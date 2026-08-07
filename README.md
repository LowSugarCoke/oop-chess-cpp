# 西洋棋 物件導向程式設計（OOP）練習套件 — Chess C++

這個專案是一個專為學習 **C++ 物件導向程式設計（OOP）** 設計的互動式練習套件。透過實作西洋棋（Chess）中各個棋子的移動合法性驗證與棋盤控制，你將能深入掌握以下核心觀念：
- **抽象類別與介面設計 (Abstraction & Interfaces)**：定義統一的 `Piece` 抽象基底類別。
- **繼承 (Inheritance)**：派生出 `Pawn`、`Rook`、`Knight` 等具體棋子類別，繼承共用屬性。
- **多型 (Polymorphism)**：藉由覆寫（Override）虛擬函式 `isValidMove` 來動態決定不同棋子的獨特行為。
- **封裝 (Encapsulation)**：在 `Board` 類別中封裝 8x8 棋盤陣列、回合管理與勝負判定，僅曝露必要的公有介面。

此套件附帶了一個**瀏覽器可玩的圖形化介面（GUI）**以及**即時單元測試面板**，讓你在撰寫程式碼的同時，能立即點擊執行測試並實際在畫面中行棋遊玩！

---

## 🚀 快速開始 (GitHub Codespaces 一鍵啟動)

1. 在本專案的 GitHub 頁面點選 **Code** -> **Create codespace on main**。
2. 啟動後，環境會自動安裝 C++ 軟體源、編譯器與專案相依套件（一鍵設定，無需本機配置）。
3. 圖形化介面服務啟動後，瀏覽器會自動彈出並打開 Forward 埠 `8080` 的網頁，你便可以開始遊玩與練習！

---

## 📂 專案資料夾結構

```
oop-chess-cpp/
├── .devcontainer/
│   └── devcontainer.json      # Codespaces 與 VS Code 容器環境設定
├── practice/                  # 你需要實作並練習的資料夾
│   ├── include/
│   │   ├── Piece.h            # 棋子基底類別、共用列舉與座標結構宣告
│   │   ├── Pawn.h             # 士兵 (Pawn) 類別宣告
│   │   ├── Rook.h             # 城堡 (Rook) 類別宣告
│   │   ├── Knight.h           # 騎士 (Knight) 類別宣告
│   │   ├── Bishop.h           # 主教 (Bishop) 類別宣告
│   │   ├── Queen.h            # 皇后 (Queen) 類別宣告
│   │   ├── King.h             # 國王 (King) 類別宣告
│   │   ├── Board.h            # 棋盤類別宣告
│   │   └── TestFramework.h    # 輕量級 C++ 單元測試框架
│   ├── src/
│   │   ├── Piece.cpp          # 棋子基底類別實作 (空，保留與 answer 共用)
│   │   ├── Pawn.cpp           # 【主要練習處】士兵的 isValidMove 實作
│   │   ├── Rook.cpp           # 【主要練習處】城堡的 isValidMove 實作
│   │   ├── Knight.cpp         # 【主要練習處】騎士的 isValidMove 實作
│   │   ├── Bishop.cpp         # 主教的 isValidMove 實作
│   │   ├── Queen.cpp          # 皇后的 isValidMove 實作
│   │   ├── King.cpp           # 國王的 isValidMove 實作
│   │   ├── Board.cpp          # 【主要練習處】getPiece、isOutOfBounds 與 movePiece 實作
│   │   ├── tests.cpp          # 完整的單元測試套件
│   │   └── adapter.cpp        # 輕量級 C++ HTTP 伺服器，將 C++ 類別橋接至網頁
│   ├── index.html             # 圖形化介面網頁 HTML
│   ├── app.js                 # 網頁控制 JavaScript
│   └── style.css              # 棋盤與測試面板樣式
├── answer/                    # 完整實作的標準答案（卡關時可參考）
│   ├── include/ (與 practice 相同，各個棋子獨立檔案)
│   ├── src/ (包含個別棋子與 Board.cpp 的標準解答)
│   └── (其他與 practice 完全相同的基礎建設)
└── README.md                  # 本說明文件
```

---

## 🎯 你的練習任務 (實作指引)

請打開 `practice/src/` 下的檔案，尋找標有 `【任務】` 與 `// 步驟` 的註解，並依序完成以下邏輯：

### 1. 實作各個棋子類別的移動驗證
- **任務一：士兵 `Pawn.cpp` 中的 `Pawn::isValidMove`**
  - 白兵必須向上（Row 增加），黑兵必須向下（Row 減少）。
  - 直走一格：目標格必須為空。
  - 首步走兩格：必須在起始行（白兵 Row 1，黑兵 Row 6），且中間格與目標格皆為空。
  - 斜吃一格：前進方向列差為 1，目標格必須有敵方棋子。
- **任務二：城堡 `Rook.cpp` 中的 `Rook::isValidMove`**
  - 必須是在同一行（Row 相同）或同一列（Col 相同）的直線移動。
  - 必須利用迴圈檢查起始點至終點之間的所有路徑，確保沒有任何棋子阻擋。
  - 終點格不能有己方棋子。
- **任務三：騎士 `Knight.cpp` 中的 `Knight::isValidMove`**
  - 移動軌跡必須符合日字型（L-shape），即行差與列差絕對值為 `(1, 2)` 或 `(2, 1)`。
  - 騎士擁有跨越特權，無需做路徑阻擋檢查。
  - 終點格不能有己方棋子。

### 2. 實作 `Board.cpp` 的棋盤與行棋統籌
- **任務四：`Board::getPiece`**
  - 取得棋盤上指定座標的棋子，若越界請拋出 `std::out_of_range` 例外。
- **任務五：`Board::isOutOfBounds`**
  - 驗證座標是否在 8x8 棋盤的合法邊界內 (0 至 7)。
- **任務六：`Board::movePiece`**
  - 行棋核心統籌：檢查遊戲是否結束、起點是否有棋子、是否為當前玩家回合、呼叫棋子的 `isValidMove`、處理吃子勝負判定（若吃掉 King 則結束遊戲並宣告贏家）、最後更新棋盤陣列並輪替回合。

---

## 🔄 核心開發循環 (Dev Loop)

在 Codespaces 中，我們為你準備了極致流暢的開發體驗：

### 方法 A：全自動 GUI 重建（推薦！✨）
1. 在編輯器中修改 `practice/src/Pawn.cpp`、`Rook.cpp`、`Knight.cpp` 等棋子實作或 `Board.cpp`。
2. 切換回網頁畫面，直接點擊底部的 **「重新編譯 C++」** 按鈕。
3. 網頁會自動向後端發送重建請求，調用編譯器編譯你的 C++ 代碼，並在成功後**自動重啟伺服器與重新整理網頁**！
4. 點擊 **「執行測試」**，在網頁上直接看見你的最新測試結果！

### 方法 B：終端機手動控制（進階）
如果你想在終端機中更精細地控制，請在 Codespaces 終端機中進入對應目錄（以 `practice` 為例）：
```bash
# 1. 進入目錄
cd practice

# 2. 建立與進入編譯資料夾
mkdir -p build && cd build

# 3. 執行 CMake 與 Make 編譯
cmake .. && make

# 4. 手動運行測試二進位檔
./tests

# 5. 運行網頁後端伺服器 (會監聽在 8080 埠)
./backend_adapter
```
*提示：如果手動啟動了 `backend_adapter`，請至網頁重新整理以套用。若要停止，可在終端機按下 `Ctrl + C`。*

---

## 🏆 驗證與挑戰

1. **讓單元測試全數通過**：點擊網頁底部測試面板的 **「執行測試」**，直到所有單元測試燈號都亮起綠色（Passed）！
2. **親自下一局棋**：在網頁上隨便拖曳選取一對士兵與騎士，動手操作並吃掉對方的國王（King），體驗親自設計的 OOP 遊戲邏輯在瀏覽器運作的成就感！
3. **遇到困難？**：如果卡關了，可以隨時參考 `answer/src/` 下對應棋子與 `Board.cpp` 裡的標準答案，比對自己的邏輯並找出差異。

祝你程式學習愉快，享受物件導向程式設計的樂趣！♟️👑

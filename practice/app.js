const API_URL = "";

// State
let gameState = null;
let selectedSquare = null; // { row, col }

// Icons
const passIcon = '<svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 10.5l4 4 8-9"/></svg>';
const failIcon = '<svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 5l10 10M15 5L5 15"/></svg>';

// DOM Elements
const boardEl = document.getElementById("chessBoard");
const resetBtnEl = document.getElementById("resetBtn");
const statusMessageEl = document.getElementById("gameStatusMessage");

const errorAlertEl = document.getElementById("errorAlert");
const errorMessageEl = document.getElementById("errorMessage");
const errorCloseBtnEl = document.getElementById("errorCloseBtn");

const runBtnEl = document.getElementById("runBtn");
const rebuildBtnEl = document.getElementById("rebuildBtn");
const passChipEl = document.getElementById("passChip");
const failChipEl = document.getElementById("failChip");
const listEl = document.getElementById("list");

// Initialize Game
async function init() {
  setupEventListeners();
  await fetchGameState();
  await runTests(true); // Run tests silently on startup to show initial progress
}

// Event Listeners Setup
function setupEventListeners() {
  resetBtnEl.addEventListener("click", () => resetGame());
  rebuildBtnEl.addEventListener("click", handleRebuild);
  errorCloseBtnEl.addEventListener("click", hideError);
  runBtnEl.addEventListener("click", () => runTests());
}

// Hide error banner
function hideError() {
  errorAlertEl.style.display = "none";
}

// Show error banner with message
function showError(msg) {
  errorMessageEl.textContent = msg;
  errorAlertEl.style.display = "flex";
  errorAlertEl.scrollIntoView({ behavior: "smooth", block: "nearest" });
}

// Fetch Board State
async function fetchGameState() {
  try {
    const res = await fetch(`${API_URL}/api/state`);
    if (!res.ok) {
      const errData = await res.json();
      throw new Error(errData.error || `HTTP 狀態碼 ${res.status}`);
    }
    gameState = await res.json();
    selectedSquare = null;
    renderBoard();
  } catch (err) {
    console.error("無法載入遊戲狀態:", err);
    showError(err.message);
  }
}

// Dispatch Action
async function dispatchAction(action, params = {}) {
  hideError();
  try {
    const res = await fetch(`${API_URL}/api/action`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ action, params })
    });
    
    if (!res.ok) {
      const errData = await res.json();
      throw new Error(errData.error || `Action 失敗，HTTP ${res.status}`);
    }
    
    gameState = await res.json();
    selectedSquare = null;
    renderBoard();
  } catch (err) {
    console.error(`執行 Action (${action}) 失敗:`, err);
    showError(err.message);
  }
}

// Reset Game
function resetGame() {
  dispatchAction("reset");
}

// Render Board Grid
function renderBoard() {
  if (!gameState) return;

  const { turn, isGameOver, hasWinner, winner, grid } = gameState;

  boardEl.innerHTML = "";

  // Render Chess board (8x8)
  // For proper white-at-bottom chess view, row 7 is at top, row 0 is at bottom!
  for (let r = 7; r >= 0; r--) {
    for (let c = 0; c < 8; c++) {
      const pieceData = grid[r][c];
      const squareEl = document.createElement("div");
      
      const isLight = (r + c) % 2 === 1; // standard light/dark pattern
      squareEl.className = `square ${isLight ? "light" : "dark"}`;
      squareEl.dataset.row = r;
      squareEl.dataset.col = c;

      // Render Piece
      if (pieceData) {
        const pieceEl = document.createElement("div");
        pieceEl.className = `piece ${pieceData.color}`;
        pieceEl.textContent = pieceData.symbol;
        squareEl.appendChild(pieceEl);

        // If game is in progress and piece matches current turn, make it playable/selectable
        if (!isGameOver && pieceData.color === turn) {
          squareEl.classList.add("playable");
        }
      }

      // Selected highlight
      if (selectedSquare && selectedSquare.row === r && selectedSquare.col === c) {
        squareEl.classList.add("selected");
      }

      // Handle square clicks
      squareEl.addEventListener("click", () => {
        if (isGameOver) return;
        
        const clickedRow = parseInt(squareEl.dataset.row);
        const clickedCol = parseInt(squareEl.dataset.col);
        const clickedPiece = grid[clickedRow][clickedCol];

        if (selectedSquare) {
          // If we click the same square, deselect
          if (selectedSquare.row === clickedRow && selectedSquare.col === clickedCol) {
            selectedSquare = null;
            renderBoard();
            return;
          }

          // If we click another piece of our own color, change selection
          if (clickedPiece && clickedPiece.color === turn) {
            selectedSquare = { row: clickedRow, col: clickedCol };
            renderBoard();
            return;
          }

          // Otherwise, execute move
          dispatchAction("move", {
            from: selectedSquare,
            to: { row: clickedRow, col: clickedCol }
          });
        } else {
          // No piece selected yet. Select clicked piece if it belongs to current turn
          if (clickedPiece && clickedPiece.color === turn) {
            selectedSquare = { row: clickedRow, col: clickedCol };
            renderBoard();
          }
        }
      });

      boardEl.appendChild(squareEl);
    }
  }

  // Update Stats Bar
  if (isGameOver) {
    if (hasWinner) {
      const winnerName = winner === "white" ? "白方" : "黑方";
      statusMessageEl.textContent = `${winnerName}吃掉國王，獲得勝利！👑🎉`;
      statusMessageEl.style.color = winner === "white" ? "#ffffff" : "#a3b3ff";
    } else {
      statusMessageEl.textContent = "遊戲平手結束！🏁";
      statusMessageEl.style.color = "var(--text-muted)";
    }
  } else {
    const turnName = turn === "white" ? "白方" : "黑方";
    statusMessageEl.textContent = `${turnName}回合 ⚪⚫`;
    statusMessageEl.style.color = turn === "white" ? "#ffffff" : "var(--accent)";
  }
}

// Run C++ Unit Tests via API
async function runTests(silent = false) {
  if (!silent) {
    runBtnEl.classList.add("loading");
    runBtnEl.disabled = true;
  }

  try {
    const res = await fetch(`${API_URL}/api/tests/run`, { method: "POST" });
    if (!res.ok) {
      throw new Error(`執行測試失敗 (HTTP ${res.status})`);
    }

    const testResults = await res.json();
    if (testResults.error) {
      throw new Error(testResults.error);
    }

    renderTestPanel(testResults);
  } catch (err) {
    console.error("執行測試時發生錯誤:", err);
    if (!silent) {
      showError(`無法執行測試: ${err.message}`);
    }
  } finally {
    if (!silent) {
      runBtnEl.classList.remove("loading");
      runBtnEl.disabled = false;
    }
  }
}

// Render the Shared Test Panel with data
function renderTestPanel(data) {
  const passed = data.passed || 0;
  const failed = data.failed || 0;
  const tests = data.tests || [];

  passChipEl.textContent = `${passed} 通過`;
  failChipEl.textContent = `${failed} 失敗`;

  if (tests.length === 0) {
    listEl.innerHTML = '<div class="empty-hint">沒有找到任何測試案例</div>';
    return;
  }

  listEl.innerHTML = tests.map((t, i) => {
    const isFail = t.status === "failed";
    const detail = isFail ? `
      <div class="row-detail">
        <p class="message">${t.message || "測試失敗，但未提供詳細錯誤訊息。"}</p>
        ${t.expected !== undefined && t.actual !== undefined ? `
        <div class="diff">
          <div><span class="label">期望值</span><span class="val expected">${t.expected}</span></div>
          <div><span class="label">實際值</span><span class="val actual">${t.actual}</span></div>
        </div>` : ""}
      </div>` : "";

    return `
      <div class="row ${isFail ? "fail" : "pass"}" data-i="${i}">
        <div class="row-head" ${isFail ? 'role="button" tabindex="0"' : ""}>
          <div class="stripe"></div>
          <div class="status-icon">${isFail ? failIcon : passIcon}</div>
          <div class="test-name">${t.name}</div>
          <div class="disclosure">▶</div>
        </div>
        ${detail}
      </div>`;
  }).join("");

  // Bind expandable drawer events to failing test rows
  listEl.querySelectorAll(".row.fail .row-head").forEach(head => {
    const toggle = () => head.parentElement.classList.toggle("open");
    head.addEventListener("click", toggle);
    head.addEventListener("keydown", e => {
      if (e.key === "Enter" || e.key === " ") { 
        e.preventDefault(); 
        toggle(); 
      }
    });
  });
}

// Handle Remake and Server self-restart
async function handleRebuild() {
  hideError();
  rebuildBtnEl.classList.add("loading");
  rebuildBtnEl.disabled = true;
  runBtnEl.disabled = true;

  const originalLabel = rebuildBtnEl.querySelector(".rebuild-label").textContent;
  
  try {
    const res = await fetch(`${API_URL}/api/dev/rebuild`, { method: "POST" });
    if (!res.ok) {
      const errData = await res.json();
      throw new Error(errData.error || `編譯失敗，HTTP 狀態碼 ${res.status}`);
    }

    rebuildBtnEl.querySelector(".rebuild-label").textContent = "重啟中...";
    rebuildBtnEl.querySelector(".rebuild-label").style.display = "inline";
    
    await sleep(1000); // Wait 1 second to let process re-execute
    
    // Poll /api/state to confirm server is back up
    let isBackUp = false;
    for (let i = 0; i < 5; ++i) {
      try {
        const check = await fetch(`${API_URL}/api/state`);
        if (check.ok) {
          isBackUp = true;
          break;
        }
      } catch (_) {
        // Silent catch: server is restarting
      }
      await sleep(300);
    }

    if (isBackUp) {
      window.location.reload();
    } else {
      throw new Error("編譯成功且伺服器已重啟，但伺服器未能在 2.5 秒內重新上線，請手動整理網頁。");
    }
  } catch (err) {
    console.error("重新編譯失敗:", err);
    showError(err.message);
    
    // Restore button state
    rebuildBtnEl.classList.remove("loading");
    rebuildBtnEl.disabled = false;
    runBtnEl.disabled = false;
    rebuildBtnEl.querySelector(".rebuild-label").textContent = originalLabel;
  }
}

function sleep(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

// Start everything
init();

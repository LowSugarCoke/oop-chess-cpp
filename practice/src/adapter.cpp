#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <thread>
#include <chrono>
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif
#include "httplib.h"
#include <nlohmann/json.hpp>
#include "Board.h"

using json = nlohmann::json;

static char* g_argv0 = nullptr;
static char** g_argv = nullptr;
static volatile bool g_should_restart = false;

static std::unique_ptr<Board> g_board = nullptr;
static std::string g_init_error = "";

std::string resetGameBoard() {
    try {
        g_board = std::make_unique<Board>();
        g_init_error = "";
        return "";
    } catch (const std::exception& e) {
        g_board = nullptr;
        g_init_error = e.what();
        return g_init_error;
    } catch (...) {
        g_board = nullptr;
        g_init_error = "Unknown error during Board initialization";
        return g_init_error;
    }
}

Board* getBoard() {
    if (!g_board && g_init_error.empty()) {
        resetGameBoard();
    }
    if (!g_board) {
        throw std::runtime_error(g_init_error.empty() ? "Game board is not initialized" : g_init_error);
    }
    return g_board.get();
}

json serializeBoard(Board* board) {
    json j;
    j["turn"] = board->getTurn() == Color::White ? "white" : "black";
    j["isGameOver"] = board->getIsGameOver();
    j["hasWinner"] = board->getHasWinner();
    j["winner"] = board->getWinner() == Color::White ? "white" : "black";

    json gridJson = json::array();
    for (int r = 0; r < 8; ++r) {
        json rowJson = json::array();
        for (int c = 0; c < 8; ++c) {
            auto piece = board->getPiece({r, c});
            if (piece == nullptr) {
                rowJson.push_back(nullptr);
            } else {
                json pieceJson;
                pieceJson["type"] = piece->getType() == PieceType::Pawn ? "pawn" :
                                    piece->getType() == PieceType::Rook ? "rook" :
                                    piece->getType() == PieceType::Knight ? "knight" :
                                    piece->getType() == PieceType::Bishop ? "bishop" :
                                    piece->getType() == PieceType::Queen ? "queen" : "king";
                pieceJson["color"] = piece->getColor() == Color::White ? "white" : "black";
                pieceJson["symbol"] = piece->getSymbol();
                pieceJson["row"] = r;
                pieceJson["col"] = c;
                rowJson.push_back(pieceJson);
            }
        }
        gridJson.push_back(rowJson);
    }
    j["grid"] = gridJson;
    return j;
}

std::string runTestsAndGetOutput() {
#ifdef _WIN32
    FILE* pipe = _popen("tests.exe", "r");
#else
    FILE* pipe = popen("./tests", "r");
#endif
    if (!pipe) {
        return "{\"error\": \"Failed to run tests binary\"}";
    }
    char buffer[256];
    std::string result = "";
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        result += buffer;
    }
#ifdef _WIN32
    _pclose(pipe);
#else
    pclose(pipe);
#endif
    return result;
}

std::string findStaticFile(const std::string& path) {
    std::ifstream f(path);
    if (f.good()) return path;
    
    std::ifstream f2("../" + path);
    if (f2.good()) return "../" + path;

    std::ifstream f3("public/" + path);
    if (f3.good()) return "public/" + path;

    std::ifstream f4("../public/" + path);
    if (f4.good()) return "../public/" + path;

    return "";
}

int main(int argc, char* argv[]) {
    g_argv0 = argv[0];
    g_argv = argv;

    httplib::Server svr;

    // Route: GET /api/state
    svr.Get("/api/state", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            Board* board = getBoard();
            res.set_content(serializeBoard(board).dump(), "application/json");
        } catch (const std::exception& e) {
            json errorJson;
            errorJson["error"] = e.what();
            res.status = 500;
            res.set_content(errorJson.dump(), "application/json");
        }
    });

    // Route: POST /api/action
    svr.Post("/api/action", [](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            auto bodyJson = json::parse(req.body);
            std::string action = bodyJson.at("action").get<std::string>();
            auto params = bodyJson.value("params", json::object());

            if (action == "reset") {
                std::string err = resetGameBoard();
                if (!err.empty()) {
                    json errorJson;
                    errorJson["error"] = err;
                    res.status = 400;
                    res.set_content(errorJson.dump(), "application/json");
                    return;
                }
            } else if (action == "move") {
                Board* board = getBoard();
                Position from, to;
                from.row = params.at("from").at("row").get<int>();
                from.col = params.at("from").at("col").get<int>();
                to.row = params.at("to").at("row").get<int>();
                to.col = params.at("to").at("col").get<int>();
                
                bool moved = board->movePiece(from, to);
                if (!moved) {
                    json errorJson;
                    errorJson["error"] = "不合法的移動軌跡！此棋子無法以此方式移動。";
                    res.status = 400;
                    res.set_content(errorJson.dump(), "application/json");
                    return;
                }
            } else {
                json errorJson;
                errorJson["error"] = "Unknown action: " + action;
                res.status = 400;
                res.set_content(errorJson.dump(), "application/json");
                return;
            }

            Board* board = getBoard();
            res.set_content(serializeBoard(board).dump(), "application/json");
        } catch (const json::exception& e) {
            json errorJson;
            errorJson["error"] = std::string("JSON 解析錯誤: ") + e.what();
            res.status = 400;
            res.set_content(errorJson.dump(), "application/json");
        } catch (const std::exception& e) {
            json errorJson;
            errorJson["error"] = e.what();
            res.status = 400;
            res.set_content(errorJson.dump(), "application/json");
        }
    });

    // Route: POST /api/tests/run
    svr.Post("/api/tests/run", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        std::string jsonStr = runTestsAndGetOutput();
        res.set_content(jsonStr, "application/json");
    });

    // Route: POST /api/dev/rebuild
    svr.Post("/api/dev/rebuild", [&svr](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        
#ifdef _WIN32
        FILE* pipe = _popen("cmake .. && cmake --build . 2>&1", "r");
#else
        FILE* pipe = popen("make 2>&1", "r");
#endif
        if (!pipe) {
            json errJson;
            errJson["error"] = "Failed to run build commands";
            res.status = 500;
            res.set_content(errJson.dump(), "application/json");
            return;
        }

        char buffer[256];
        std::string makeOutput = "";
        while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
            makeOutput += buffer;
        }
#ifdef _WIN32
        int exitCode = _pclose(pipe);
#else
        int exitCode = pclose(pipe);
#endif

        if (exitCode != 0) {
            json errJson;
            errJson["error"] = "編譯失敗 (Compilation failed):\n" + makeOutput;
            res.status = 400;
            res.set_content(errJson.dump(), "application/json");
            return;
        }

        g_should_restart = true;
        
        json successJson;
        successJson["success"] = true;
        successJson["message"] = "Rebuild successful! Restarting server...";
        res.set_content(successJson.dump(), "application/json");

        std::thread([](httplib::Server* server) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            server->stop();
        }, &svr).detach();
    });

    // Serve Static Files manually
    svr.Get("/(.*)", [](const httplib::Request& req, httplib::Response& res) {
        std::string target = req.path == "/" ? "index.html" : req.path.substr(1);
        std::string actualPath = findStaticFile(target);
        
        if (actualPath.empty()) {
            res.status = 404;
            res.set_content("File Not Found: " + target, "text/plain");
            return;
        }

        std::ifstream in(actualPath, std::ios::binary);
        if (!in) {
            res.status = 404;
            res.set_content("File Not Found: " + target, "text/plain");
            return;
        }

        std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        
        std::string mime = "text/plain";
        if (target.size() >= 5 && target.substr(target.size() - 5) == ".html") mime = "text/html";
        else if (target.size() >= 3 && target.substr(target.size() - 3) == ".js") mime = "application/javascript";
        else if (target.size() >= 4 && target.substr(target.size() - 4) == ".css") mime = "text/css";
        else if (target.size() >= 4 && target.substr(target.size() - 4) == ".png") mime = "image/png";

        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content(content, mime);
    });

    std::cout << "Server starting on http://localhost:8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    if (g_should_restart) {
        std::cout << "Re-executing newly compiled binary: " << g_argv0 << "..." << std::endl;
#ifdef _WIN32
        // On Windows execv is _execv
        _execv(g_argv0, g_argv);
#else
        execv(g_argv0, g_argv);
#endif
        perror("execv failed");
        return 1;
    }

    return 0;
}

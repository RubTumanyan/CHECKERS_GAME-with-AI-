#include "engine.h"
#include "ai.h"
#include <iostream>
#include <iomanip>

void printBoard(const CheckersEngine& engine) {
    std::cout << "\n   0 1 2 3 4 5 6 7\n";
    std::cout << "  -----------------\n";

    for (int y = 0; y < 8; y++) {
        std::cout << y << " |";
        for (int x = 0; x < 8; x++) {
            Piece p = engine.getPiece(x, y);
            char c = '.';

            if (p == Piece::WHITE_MAN)  c = 'w';
            if (p == Piece::BLACK_MAN)  c = 'b';
            if (p == Piece::WHITE_KING) c = 'W';
            if (p == Piece::BLACK_KING) c = 'B';

            std::cout << c << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

bool movesEqual(const Move& a, const Move& b) {
    return a.fx == b.fx && a.fy == b.fy &&
           a.tx == b.tx && a.ty == b.ty;
}

int main() {
    CheckersEngine engine;
    engine.initBoard();

    CheckersAI ai(engine, false); // AI = BLACK

    while (true) {
        printBoard(engine);

        // ================= PLAYER (WHITE) =================
        auto playerMoves = engine.generateMoves(true);
        if (playerMoves.empty()) {
            std::cout << "You have no moves. AI wins!\n";
            break;
        }

        std::cout << "Your move (fx fy tx ty): ";

        int fx, fy, tx, ty;
        std::cin >> fx >> fy >> tx >> ty;

        Move userMove(fx, fy, tx, ty);
        bool valid = false;

        for (auto& m : playerMoves) {
            if (movesEqual(m, userMove)) {
                engine.makeMove(m);
                valid = true;
                break;
            }
        }

        if (!valid) {
            std::cout << "Invalid move! Try again.\n";
            continue;
        }

        // ================= AI (BLACK) =================
        auto aiMoves = engine.generateMoves(false);
        if (aiMoves.empty()) {
            printBoard(engine);
            std::cout << "AI has no moves. You win!\n";
            break;
        }

        Move aiMove = ai.findBestMove(4);
        std::cout << "AI move: " << aiMove.fx << " " << aiMove.fy
                  << " -> " << aiMove.tx << " " << aiMove.ty << "\n";

        engine.makeMove(aiMove);
    }

    return 0;
}
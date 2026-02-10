#include "ai.h"

CheckersAI::CheckersAI(CheckersEngine& e, bool white)
    : engine(e), isWhite(white) {}
Move CheckersAI::findBestMove(int depth) {
    auto moves = engine.generateMoves(false);
    Move bestMove = moves[0];
    int bestScore = -100000;

    for (auto& m : moves) {
        engine.makeMove(m);
        int score = minimax(depth - 1, false);
        engine.undoMove(m);

        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}

int CheckersAI::minimax(int depth, bool maximizing) {
    if (depth == 0) return evaluate();

    auto moves = engine.generateMoves(maximizing);

    if (maximizing) {
        int best = -100000;
        for (auto& m : moves) {
            engine.makeMove(m);
            best = std::max(best, minimax(depth - 1, false));
            engine.undoMove(m);
        }
        return best;
    } else {
        int best = 100000;
        for (auto& m : moves) {
            engine.makeMove(m);
            best = std::min(best, minimax(depth - 1, true));
            engine.undoMove(m);
        }
        return best;
    }
}

int CheckersAI::evaluate() {
    int score = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            Piece p = engine.getPiece(x, y);



            if (p == Piece::WHITE_MAN) score += 10;
            if (p == Piece::BLACK_MAN) score -= 10;
            if (p == Piece::WHITE_KING) score += 20;
            if (p == Piece::BLACK_KING) score -= 20;
        }
    }

    return score;
}

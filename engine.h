#pragma once
#include <vector>
#include <cstdint>

enum class Piece : uint8_t {
    EMPTY = 0,
    WHITE_MAN,
    WHITE_KING,
    BLACK_MAN,
    BLACK_KING,
};

struct Move {
    int fx, fy;        // from
    int tx, ty;        // to
    bool capture;

    // needed for undo(cancel move)
    Piece capturedPiece = Piece::EMPTY;
    int cx = -1, cy = -1;

    Move(int fromX, int fromY, int toX, int toY, bool cap = false)
        : fx(fromX), fy(fromY), tx(toX), ty(toY), capture(cap) {}
};

class CheckersEngine {
public:
    Piece getPiece(int x, int y) const { return board[y][x]; }
    void initBoard();
    std::vector<Move> generateMoves(bool whiteTurn);
    void makeMove(Move& m);
    void undoMove(const Move& m);

private:
    Piece board[8][8];

    bool inBoard(int x, int y) const {
        return x >= 0 && x < 8 && y >= 0 && y < 8;
    }

    bool isWhite(Piece p) const {
        return p == Piece::WHITE_MAN || p == Piece::WHITE_KING;
    }

    bool isBlack(Piece p) const {
        return p == Piece::BLACK_MAN || p == Piece::BLACK_KING;
    }

    bool isEnemy(Piece a, Piece b) const {
        if (a == Piece::EMPTY || b == Piece::EMPTY) return false;
        return (isWhite(a) && isBlack(b)) || (isBlack(a) && isWhite(b));
    }

    void addMove(std::vector<Move>& moves, int fx, int fy, int tx, int ty, bool capture = false) {
        moves.push_back(Move(fx, fy, tx, ty, capture));
    }

    void addCaptures(std::vector<Move>& moves, int x, int y, Piece p);
};

#pragma once
#include "engine.h"

class CheckersAI {
private:
    CheckersEngine& engine;
    bool isWhite;   // AI is playing for white or Black

public:
    CheckersAI(CheckersEngine& e, bool white); // Constructor for AI

    Move findBestMove(int depth);

private:
    int minimax(int depth, bool maximizing);
    int evaluate();
};

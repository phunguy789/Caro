#pragma once
#include "Board.h"
#include "AI.h"
class Game
{
    public:
    Board board;
    AI ai;
    char turn, winner;
    bool gameOver;
    int mode, difficulty;
    Game();
    void reset();
    void playMove(int x, int y);
};
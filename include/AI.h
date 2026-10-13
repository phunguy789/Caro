#pragma once
#include "Board.h"
#include <utility>
using namespace std;
class AI
{
    public:
    AI();
    pair<int, int> makeMove(Board &board, char turn, int difficulty);
    int lineScore(Board &board, int i, int j, char turn );
};
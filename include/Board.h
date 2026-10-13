#pragma once
const int N = 15;
class Board
{
    public:
    char a[N][N];
    Board();
    void reset();
    bool checkWin(int x, int y);
    bool isDraw();
};
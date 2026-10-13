
#include "Board.h"
#include <cstring>
Board::Board()
{
    reset();
}
void Board::reset()
{
    memset(a, '.', sizeof(a));
}
bool Board::checkWin(int i, int j)
{
    char c = a[i][j];
    int dx[] = {0, 1, 1, 1}, dy[] = {1, 0, 1, -1};
    for (int k = 0; k < 4; k++)
    {
        int cnt = 1;
        for (int d = -1; d <= 1; d += 2)
        {
            int x = i + dx[k] * d, y = j + dy[k] * d;
            while (x >= 0 && x < N && y >= 0 && y < N && a[x][y] == c)
            {
                cnt++;
                x += dx[k] * d;
                y += dy[k] * d;
            }
        }
        if (cnt >= 5) return true;
    }
    return false;
}
bool Board::isDraw()
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (a[i][j] == '.') return false;
    return true;
}

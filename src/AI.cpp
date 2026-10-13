#include <utility>
#include "AI.h"
#include <vector>
#include <cstdlib>
using namespace std;
AI::AI()
{
}
pair<int,int> AI::makeMove(Board &board, char turn, int difficulty)
{
    vector<pair<int,int>> v;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board.a[i][j] == '.') v.push_back({i,j});
    if (v.empty()) return {-1, -1};
    int bi = v[0].first, bj = v[0].second;
    if (difficulty == 1)
    {
        auto p = v[rand() % v.size()];
        bi = p.first;
        bj = p.second;
    }
    else
    {
        bool found = false;
        // Uu tien nuoc AI thang ngay
        for (auto [i,j] : v)
        {
            board.a[i][j] = turn;
            bool win = board.checkWin(i,j);
            board.a[i][j] = '.';
            if (win)
            {
                bi = i;
                bj = j;
                found = true;
                break;
            }
        }
        // Uu tien chan nuoc thang cua doi thu
        char enemy = (turn == 'X' ? 'O' : 'X');
        if (!found)
            for (auto [i,j] : v)
            {
                board.a[i][j] = enemy;
                bool win = board.checkWin(i,j);
                board.a[i][j] = '.';
                if (win)
                {
                    bi = i;
                    bj = j;
                    found = true;
                    break;
                }
            }
        // Hard: danh gia tan cong va phong thu
        if (!found && difficulty == 3)
        {
            int best = -1;
            for (auto [i,j] : v)
            {
                int s = lineScore(board,i,j,turn) * 11 / 10 + lineScore(board,i,j,enemy);
                if (s > best)
                {
                    best = s;
                    bi = i;
                    bj = j;
                }
            }
            found = true;
        }
        // Medium: chon o gan cac quan co
        if (!found)
        {
            vector<pair<int,int>> near;
            for (auto [i,j] : v)
            {
                bool ok = false;
                for (int x = max(0,i-1); x <= min(N-1,i+1); x++)
                    for (int y = max(0,j-1); y <= min(N-1,j+1); y++)
                        if (board.a[x][y] != '.') ok = true;
                if (ok) near.push_back({i,j});
            }
            if (!near.empty())
            {
                auto p = near[rand() % near.size()];
                bi = p.first;
                bj = p.second;
            }
        }
    }
    board.a[bi][bj] = turn;
    return {bi, bj};
}
int AI::lineScore(Board &board, int i, int j, char turn)
{
    board.a[i][j] = turn;
    int score = 0;
    int dx[] = {0,1,1,1}, dy[] = {1,0,1,-1};
    for (int k = 0; k < 4; k++)
    {
        int cnt = 1, open = 0;
        for (int d = -1; d <= 1; d += 2)
        {
            int x = i + dx[k] * d, y = j + dy[k] * d;
            while (x >= 0 && x < N && y >= 0 && y < N && board.a[x][y] == turn)
            {
                cnt++;
                x += dx[k] * d;
                y += dy[k] * d;
            }
            if (x >= 0 && x < N && y >= 0 && y < N && board.a[x][y] == '.') open++;
        }
        if (cnt >= 5) score += 1000000;
        else if (cnt == 4 && open == 2) score += 100000;
        else if (cnt == 4 && open == 1) score += 10000;
        else if (cnt == 3 && open == 2) score += 3000;
        else if (cnt == 3 && open == 1) score += 300;
        else if (cnt == 2 && open == 2) score += 100;
        else if (cnt == 2 && open == 1) score += 10;
    }
    board.a[i][j] = '.';
    return score;
}

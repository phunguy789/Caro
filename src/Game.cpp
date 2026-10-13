#include "Game.h"
#include <utility>
using namespace std;
Game::Game()
{
    reset();
}
void Game::reset()
{
    board.reset();
    turn = 'X';
    gameOver = false;
    winner = '.';
}
void Game::playMove(int x, int y)
{
    if (gameOver) return;
    if (board.a[x][y] != '.') return;
    board.a[x][y] = turn;
    if (board.checkWin(x, y))
    {
        gameOver = true;
        winner = turn;
    }
    else if (board.isDraw())
    {
        gameOver = true;
        winner = 'D';
    }
    else
    {
        if (mode == 2 && turn == 'X')
        {
            turn = 'O';
            pair<int, int> ai_move = ai.makeMove(board, turn, difficulty);
            int ai_x = ai_move.first;
            int ai_y = ai_move.second;
            if (board.checkWin(ai_x, ai_y))
            {
                gameOver = true;
                winner = turn;
            }
            if (board.isDraw())
            {
                gameOver = true;
                winner = 'D';
            }
            if (!gameOver) turn = 'X';
        }
        else if (turn == 'X') turn = 'O';
        else turn = 'X';
    }
}

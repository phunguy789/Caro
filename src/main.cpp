#include<bits/stdc++.h>
#include <SFML/Graphics.hpp>
#include <cstring>
#include <cstdlib>
using namespace std;
const int N = 15;
const float cell = 40.f, ox = 100.f, oy = 100.f;
int screen = 0; // 0: menu, 1: game
int mode = 0;   // 1: PvP, 2: PvAI
int difficulty = 1; // 1: Easy, 2: Medium, 3: Hard
char a[N][N];
char turn = 'X';
bool gameOver = false;
char winner = '.';
bool checkWin(int x, int y)
{
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    for (int k = 0; k < 4; k++)
    {
        int cnt = 1;
        for (int s = -1; s <= 1; s += 2)
        {
            int i = x + dx[k] * s, j = y + dy[k] * s;
            while (i >= 0 && i < N && j >= 0 && j < N && a[i][j] == a[x][y])
            {
                cnt++;
                i += dx[k] * s;
                j += dy[k] * s;
            }
        }
        if (cnt >= 5) return true;
    }
    return false;
}
bool isDraw()
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (a[i][j] == '.') return false;
    return true;
}
void resetGame()
{
    memset(a, '.', sizeof(a));
    turn = 'X';
    gameOver = false;
    winner = '.';
}
void drawBoard(sf::RenderWindow &w, sf::Font &font)
{
    w.clear(sf::Color(240, 217, 181));
    for (int i = 0; i <= N; i++)
    {
        sf::RectangleShape h({N * cell, 1.f});
        h.setPosition({ox, oy + i * cell});
        h.setFillColor(sf::Color(90, 60, 40));
        w.draw(h);
        sf::RectangleShape v({1.f, N * cell});
        v.setPosition({ox + i * cell, oy});
        v.setFillColor(sf::Color(90, 60, 40));
        w.draw(v);
    }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            float x = ox + j * cell, y = oy + i * cell;
            if (a[i][j] == 'X')
            {
                sf::RectangleShape l1({36.f, 3.f}), l2({36.f, 3.f});
                l1.setOrigin({18.f, 1.5f});
                l2.setOrigin({18.f, 1.5f});
                l1.setPosition({x + cell / 2, y + cell / 2});
                l2.setPosition({x + cell / 2, y + cell / 2});
                l1.setRotation(sf::degrees(45.f));
                l2.setRotation(sf::degrees(-45.f));
                l1.setFillColor(sf::Color::Red);
                l2.setFillColor(sf::Color::Red);
                w.draw(l1);
                w.draw(l2);
            }
            else if (a[i][j] == 'O')
            {
                sf::CircleShape c(14.f);
                c.setPosition({x + 6.f, y + 6.f});
                c.setFillColor(sf::Color::Transparent);
                c.setOutlineThickness(3.f);
                c.setOutlineColor(sf::Color::Blue);
                w.draw(c);
            }
        }
    sf::RectangleShape bar({800.f, 60.f});
    bar.setPosition({0.f, 0.f});
    bar.setFillColor(sf::Color(70, 50, 40));
    w.draw(bar);
    sf::Text t(font, "", 24);
    if (!gameOver)
    {
        if (turn == 'X') t.setString("Current turn: X");
        else t.setString("Current turn: O");
    }
    else
    {
        if (winner == 'X') t.setString("Player X wins! Press R to restart");
        else if (winner == 'O') t.setString("Player O wins! Press R to restart");
        else t.setString("Draw! Press R to restart");
    }
    t.setPosition({20.f, 12.f});
    t.setFillColor(sf::Color::White);
    w.draw(t);

    sf::RectangleShape b1({150.f, 45.f}), b2({150.f, 45.f});
    b1.setPosition({240.f, 730.f});
    b2.setPosition({410.f, 730.f});
    b1.setFillColor(sf::Color(60, 120, 70));
    b2.setFillColor(sf::Color(170, 60, 60));
    w.draw(b1);
    w.draw(b2);
    sf::Text t1(font, "Restart", 22);
    sf::Text t2(font, "Menu", 22);
    t1.setPosition({275.f, 739.f});
    t2.setPosition({455.f, 739.f});;
    t1.setFillColor(sf::Color::White);
    t2.setFillColor(sf::Color::White);
    w.draw(t1);
    w.draw(t2);

    w.display();
}
void drawMenu(sf::RenderWindow &w, sf::Font &font)
{
    w.clear(sf::Color(240, 217, 181));
    sf::Text title(font, "CARO GAME", 48);
    title.setFillColor(sf::Color(90, 60, 40));
    title.setPosition({245.f, 120.f});
    w.draw(title);
    sf::RectangleShape b1({300.f, 60.f}), b2({300.f, 60.f}), b3({300.f, 60.f});
    b1.setPosition({250.f, 280.f});
    b2.setPosition({250.f, 370.f});
    b3.setPosition({250.f, 460.f});
    b1.setFillColor(sf::Color(90, 60, 40));
    b2.setFillColor(sf::Color(90, 60, 40));
    b3.setFillColor(sf::Color(90, 60, 40));
    w.draw(b1);
    w.draw(b2);
    w.draw(b3);
    sf::Text t1(font, "Player vs Player", 24);
    sf::Text t2(font, "Player vs AI", 24);
    sf::Text t3(font, "Exit", 24);
    t1.setPosition({310.f, 295.f});
    t2.setPosition({330.f, 385.f});
    t3.setPosition({375.f, 475.f});
    t1.setFillColor(sf::Color::White);
    t2.setFillColor(sf::Color::White);
    t3.setFillColor(sf::Color::White);
    w.draw(t1);
    w.draw(t2);
    w.draw(t3);
    w.display();
}
void drawDifficultyMenu(sf::RenderWindow &w, sf::Font &font)
{
    w.clear(sf::Color(35, 40, 50));
    sf::Text title(font, "Choose Difficulty", 36);
    title.setPosition({250.f, 150.f});
    w.draw(title);
    string s[3] = {"Easy", "Medium", "Hard"};
    for (int i = 0; i < 3; i++)
    {
        sf::RectangleShape b({300.f, 60.f});
        b.setPosition({250.f, 250.f + i * 90.f});
        b.setFillColor(sf::Color(60, 100 + i * 30, 80));
        w.draw(b);
        sf::Text t(font, s[i], 26);
        t.setPosition({365.f, 265.f + i * 90.f});
        w.draw(t);
    }
    sf::Text back(font, "Back", 22);
    back.setPosition({360.f, 540.f});
    w.draw(back);
    w.display();
}
int lineScore(int i, int j, char c)
{
    a[i][j] = c;
    int score = 0;
    int dx[] = {0, 1, 1, 1}, dy[] = {1, 0, 1, -1};
    for (int k = 0; k < 4; k++)
    {
        int cnt = 1, open = 0;
        for (int d = -1; d <= 1; d += 2)
        {
            int x = i + dx[k] * d, y = j + dy[k] * d;
            while (x >= 0 && x < N && y >= 0 && y < N && a[x][y] == c)
            {
                cnt++;
                x += dx[k] * d;
                y += dy[k] * d;
            }
            if (x >= 0 && x < N && y >= 0 && y < N && a[x][y] == '.')
                open++;
        }
        if (cnt >= 5) score += 1000000;
        else if (cnt == 4 && open == 2) score += 100000;
        else if (cnt == 4 && open == 1) score += 10000;
        else if (cnt == 3 && open == 2) score += 3000;
        else if (cnt == 3 && open == 1) score += 300;
        else if (cnt == 2 && open == 2) score += 100;
        else if (cnt == 2 && open == 1) score += 10;
    }
    a[i][j] = '.';
    return score;
}
void aiMove()
{
    vector<pair<int, int>> v;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (a[i][j] == '.') v.push_back({i, j});
    if (v.empty()) return;
    int bi = v[0].first, bj = v[0].second;
    if (difficulty == 1)
    {
        bi = v[rand() % v.size()].first;
        bj = v[rand() % v.size()].second;
    }
    else
    {
        bool found = false;
        // Uu tien nuoc AI thang ngay
        for (auto [i, j] : v)
        {
            a[i][j] = 'O';
            bool win = checkWin(i, j);
            a[i][j] = '.';
            if (win)
            {
                bi = i;
                bj = j;
                found = true;
                break;
            }
        }
        // Neu chua thang duoc, chan nuoc thang cua nguoi choi
        if (!found)
            for (auto [i, j] : v)
            {
                a[i][j] = 'X';
                bool win = checkWin(i, j);
                a[i][j] = '.';
                if (win)
                {
                    bi = i;
                    bj = j;
                    found = true;
                    break;
                }
            }
        // Hard danh gia ca the tan cong va phong thu
        if (!found && difficulty == 3)
        {
            int best = -1;
            for (auto [i, j] : v)
            {
                int s = lineScore(i, j, 'O') * 11 / 10 + lineScore(i, j, 'X');
                if (s > best)
                {
                    best = s;
                    bi = i;
                    bj = j;
                }
            }
            found = true;
        }
        // Medium chon mot o gan cac quan da co
        if (!found)
        {
            vector<pair<int, int>> near;
            for (auto [i, j] : v)
            {
                bool ok = false;
                for (int x = max(0, i - 1); x <= min(N - 1, i + 1); x++)
                    for (int y = max(0, j - 1); y <= min(N - 1, j + 1); y++)
                        if (a[x][y] != '.') ok = true;
                if (ok) near.push_back({i, j});
            }
            if (!near.empty())
            {
                bi = near[rand() % near.size()].first;
                bj = near[rand() % near.size()].second;
            }
            else
            {
                bi = N / 2;
                bj = N / 2;
            }
        }
    }
    a[bi][bj] = 'O';
    if (checkWin(bi, bj))
    {
        gameOver = true;
        winner = 'O';
    }
    else if (isDraw())
    {
        gameOver = true;
        winner = 'D';
    }
}
int main()
{
    srand(time(0));
    resetGame();
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) return 1;
    sf::RenderWindow w(sf::VideoMode({800u, 800u}), "Caro Game");
    while (w.isOpen())
    {
        while (const auto e = w.pollEvent())
        {
            if (e->is<sf::Event::Closed>()) w.close();
            if (const auto *m = e->getIf<sf::Event::MouseButtonPressed>())
            {
                if (m->button == sf::Mouse::Button::Left)
                {
                    int x = m->position.x, y = m->position.y;
                    if (screen == 0)
                    {
                        if (x >= 250 && x <= 550 && y >= 280 && y <= 340)
                        {
                            mode = 1;
                            screen = 1;
                            resetGame();
                        }
                        else if (x >= 250 && x <= 550 && y >= 370 && y <= 430)
                        {
                            mode = 2;
                            screen = 2;
                        }
                        else if (x >= 250 && x <= 550 && y >= 460 && y <= 520)
                            w.close();
                    }
                    
                    else if (screen == 1)
                    {
                        if (x >= 240 && x <= 390 && y >= 730 && y <= 775)
                            resetGame();
                        else if (x >= 410 && x <= 560 && y >= 730 && y <= 775)
                        {
                            screen = 0;
                            resetGame();
                        }
                        else if (!gameOver)
                        {
                            int i = (y - oy) / cell;
                            int j = (x - ox) / cell;
                            if (i >= 0 && i < N && j >= 0 && j < N && a[i][j] == '.')
                            {
                                a[i][j] = turn;
                                if (checkWin(i, j))
                                {
                                    gameOver = true;
                                    winner = turn;
                                }
                                else if (isDraw())
                                {
                                    gameOver = true;
                                    winner = 'D';
                                }
                                else if (mode == 2 && turn == 'X')
                                {
                                    turn = 'O';
                                    aiMove();
                                    if (!gameOver) turn = 'X';
                                }
                                else if (turn == 'X') turn = 'O';
                                else turn = 'X';
                            }
                        }
                    }
                    else if (screen == 2)
                    {
                        if (x >= 250 && x <= 550 && y >= 250 && y <= 310)
                        {
                            difficulty = 1;
                            resetGame();
                            screen = 1;
                        }
                        else if (x >= 250 && x <= 550 && y >= 340 && y <= 400)
                        {
                            difficulty = 2;
                            resetGame();
                            screen = 1;
                        }
                        else if (x >= 250 && x <= 550 && y >= 430 && y <= 490)
                        {
                            difficulty = 3;
                            resetGame();
                            screen = 1;
                        }
                        else if (y >= 530 && y <= 580)
                            screen = 0;
                    }
                }
            }
            if (const auto *k = e->getIf<sf::Event::KeyPressed>())
            {
                if (k->code == sf::Keyboard::Key::Escape)
                {
                    if (screen == 1) screen = 0;
                    else w.close();
                }
                if (k->code == sf::Keyboard::Key::R && screen == 1)
                    resetGame();
            }
        }
        if (screen == 0) drawMenu(w, font);
        else if (screen == 2) drawDifficultyMenu(w, font);
        else drawBoard(w, font);
    }
    return 0;
}


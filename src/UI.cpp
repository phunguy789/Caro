
#include "UI.h"
#include <string>
#include <algorithm>
using namespace std;
const float cell = 40.f, ox = 100.f, oy = 100.f;
UI::UI()
{
}
void UI::drawMenu(sf::RenderWindow &w, sf::Font &font)
{
    w.clear(sf::Color(240, 240, 220));
    sf::Text title(font, "CARO GAME", 48);
    title.setFillColor(sf::Color::Black);
    title.setPosition({260.f, 140.f});
    w.draw(title);
    string s[] = {"Player vs Player", "Player vs AI", "Exit"};
    float y[] = {280.f, 370.f, 460.f};
    for (int i = 0; i < 3; i++)
    {
        sf::RectangleShape b({300.f, 60.f});
        b.setPosition({250.f, y[i]});
        b.setFillColor(sf::Color(180, 210, 180));
        b.setOutlineThickness(2.f);
        b.setOutlineColor(sf::Color::Black);
        w.draw(b);
        sf::Text t(font, s[i], 24);
        t.setFillColor(sf::Color::Black);
        t.setPosition({285.f, y[i] + 15.f});
        w.draw(t);
    }
    w.display();
}
void UI::drawDifficultyMenu(sf::RenderWindow &w, sf::Font &font)
{
    w.clear(sf::Color(240, 240, 220));
    sf::Text title(font, "Choose Difficulty", 36);
    title.setFillColor(sf::Color::Black);
    title.setPosition({235.f, 150.f});
    w.draw(title);
    string s[] = {"Easy", "Medium", "Hard", "Back"};
    float y[] = {250.f, 340.f, 430.f, 530.f};
    for (int i = 0; i < 4; i++)
    {
        sf::RectangleShape b({300.f, 60.f});
        b.setPosition({250.f, y[i]});
        b.setFillColor(sf::Color(180, 210, 180));
        b.setOutlineThickness(2.f);
        b.setOutlineColor(sf::Color::Black);
        w.draw(b);
        sf::Text t(font, s[i], 24);
        t.setFillColor(sf::Color::Black);
        t.setPosition({350.f, y[i] + 15.f});
        w.draw(t);
    }
    w.display();
}
void UI::drawBoard(sf::RenderWindow &w, sf::Font &font, Game &game)
{
    w.clear(sf::Color(240, 240, 220));
    float cell = 40.f, ox = 100.f, oy = 100.f;
    for (int i = 0; i <= N; i++)
    {
        sf::RectangleShape h({N * cell, 1.f});
        h.setPosition({ox, oy + i * cell});
        h.setFillColor(sf::Color::Black);
        w.draw(h);
        sf::RectangleShape v({1.f, N * cell});
        v.setPosition({ox + i * cell, oy});
        v.setFillColor(sf::Color::Black);
        w.draw(v);
    }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (game.board.a[i][j] != '.')
            {
                sf::Text t(font, string(1, game.board.a[i][j]), 30);
                t.setFillColor(game.board.a[i][j] == 'X' ? sf::Color::Red : sf::Color::Blue);
                t.setPosition({ox + j * cell + 10.f, oy + i * cell + 3.f});
                w.draw(t);
            }
    sf::Text turn(font, "Turn: " + string(1, game.turn), 22);
    turn.setFillColor(sf::Color::Black);
    turn.setPosition({330.f, 20.f});
    w.draw(turn);
    string s[] = {"Restart", "Menu"};
    float x[] = {240.f, 410.f};
    for (int i = 0; i < 2; i++)
    {
        sf::RectangleShape b({150.f, 45.f});
        b.setPosition({x[i], 730.f});
        b.setFillColor(sf::Color(180, 210, 180));
        b.setOutlineThickness(2.f);
        b.setOutlineColor(sf::Color::Black);
        w.draw(b);
        sf::Text t(font, s[i], 20);
        t.setFillColor(sf::Color::Black);
        t.setPosition({x[i] + 35.f, 740.f});
        w.draw(t);
    }
    if (game.gameOver)
    {
        string s;
        if (game.winner == 'X') s = game.mode == 2 ? "You Win!" : "Player X Wins!";
        else if (game.winner == 'O') s = game.mode == 2 ? "AI Wins!" : "Player O Wins!";
        else s = "Draw!";
        sf::RectangleShape box({300.f, 150.f});
        box.setPosition({250.f, 325.f});
        box.setFillColor(sf::Color::White);
        box.setOutlineThickness(3.f);
        box.setOutlineColor(sf::Color::Black);
        w.draw(box);
        sf::Text t(font, s, 30);
        t.setFillColor(sf::Color(170, 40, 40));
        sf::FloatRect r = t.getLocalBounds();
        t.setOrigin({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
        t.setPosition({400.f, 375.f});
        w.draw(t);
    }
    w.display();
}

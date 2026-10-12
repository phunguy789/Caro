
#include <SFML/Graphics.hpp>
const int N = 15;
const float cell = 40.f, ox = 100.f, oy = 100.f;
char a[N][N];
void drawBoard(sf::RenderWindow &w)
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
    w.display();
}
int main()
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            a[i][j] = '.';
    sf::RenderWindow w(sf::VideoMode({800u, 800u}), "Caro Game");
    char turn = 'X';
    while (w.isOpen())
    {
        while (const auto e = w.pollEvent())
        {
            if (e->is<sf::Event::Closed>())
                w.close();
            if (const auto *m = e->getIf<sf::Event::MouseButtonPressed>())
            {
                if (m->button == sf::Mouse::Button::Left)
                {
                    int x = (m->position.y - oy) / cell;
                    int y = (m->position.x - ox) / cell;
                    if (x >= 0 && x < N && y >= 0 && y < N && a[x][y] == '.')
                    {
                        a[x][y] = turn;
                        if (turn == 'X') turn = 'O';
                        else turn = 'X';
                    }
                }
            }
        }
        drawBoard(w);
    }
    return 0;
}

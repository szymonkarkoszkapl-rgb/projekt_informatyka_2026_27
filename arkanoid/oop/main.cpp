#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

int main()
{
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({ (unsigned)WIDTH, (unsigned)HEIGHT }), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    int klatka = 0;

    std::vector<Stone> bloki;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.F;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            pal.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            pal.moveRight();
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(pal))
            std::cout << "HIT PADDLE\n";
        for (int i = 0; i < (int)bloki.size(); i++)
        {
            float bx = bloki[i].getPosition().x;
            float by = bloki[i].getPosition().y;
            float bw = bloki[i].getSize().x;
            float bh = bloki[i].getSize().y;
            float px = pilka.getX();
            float py = pilka.getY();
            float r = pilka.getRadius();

            if (px + r > bx && px - r < bx + bw && py + r > by && py - r < by + bh)
            {
                pilka.bounceY();
                bloki[i].trafienie();
                std::cout << "TRAFIONY BLOK\n";
                break;
            }
        }

        for (int i = 0; i < (int)bloki.size(); i++)
        {
            if (bloki[i].isDestroyed())
            {
                bloki.erase(bloki.begin() + i);
                i--;
            }
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
            break;
        }

        klatka++;
        if (klatka % 30 == 0)
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
            << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;

        window.clear(sf::Color(20, 20, 30));
        for (auto& blok : bloki)
            blok.draw(window);
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }
}
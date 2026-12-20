#include "Game.h"
#include "GameState.h"
#include <iostream>

const float WIDTH = 800.f;
const float HEIGHT = 600.f;

const int ILOSC_KOLUMN = 6;
const int ILOSC_WIERSZY = 7;
const float ROZMIAR_BLOKU_Y = 25.f;
const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Game::Game()
    : m_paletka(400.f, 560.f, 100.f, 20.f, 8.f),
    m_pilka(400.f, 350.f, 4.f, 3.f, 8.f),
    m_klatka(0),
    m_koniecGry(false)
{
    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::update(sf::Time dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        m_paletka.moveLeft();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        m_paletka.moveRight();
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka))
        std::cout << "HIT PADDLE\n";

    for (int i = 0; i < (int)m_bloki.size(); i++)
    {
        float bx = m_bloki[i].getPosition().x;
        float by = m_bloki[i].getPosition().y;
        float bw = m_bloki[i].getSize().x;
        float bh = m_bloki[i].getSize().y;
        float px = m_pilka.getX();
        float py = m_pilka.getY();
        float r = m_pilka.getRadius();

        if (px + r > bx && px - r < bx + bw && py + r > by && py - r < by + bh)
        {
            m_pilka.bounceY();
            m_bloki[i].trafienie();
            std::cout << "TRAFIONY BLOK\n";
            break;
        }
    }

    for (int i = 0; i < (int)m_bloki.size(); i++)
    {
        if (m_bloki[i].isDestroyed())
        {
            m_bloki.erase(m_bloki.begin() + i);
            i--;
        }
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_koniecGry = true;
        return;
    }

    m_klatka++;
    if (m_klatka % 30 == 0)
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
        << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
}

void Game::render(sf::RenderTarget& target)
{
    for (auto& blok : m_bloki)
        blok.draw(target);
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::zapiszGre(const std::string& nazwaPliku)
{
    GameState stan;
    stan.capture(m_paletka, m_pilka, m_bloki);
    return stan.saveToFile(nazwaPliku);
}

bool Game::wczytajGre(const std::string& nazwaPliku)
{
    GameState stan;
    if (!stan.loadFromFile(nazwaPliku))
        return false;

    stan.apply(m_paletka, m_pilka, m_bloki, sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y));
    m_klatka = 0;
    m_koniecGry = false;
    return true;
}
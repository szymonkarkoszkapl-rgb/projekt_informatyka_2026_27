#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"

enum class StanGry { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    StanGry currentState = StanGry::Menu;
    sf::Clock zegar;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == StanGry::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
                    {
                        game = Game();
                        currentState = StanGry::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                    {
                        std::cout << "Najlepsze wyniki...\n";
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                    {
                        window.close();
                    }
                }
                else if (currentState == StanGry::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                        currentState = StanGry::Menu;
                }
            }
        }

        sf::Time dt = zegar.restart();
        if (currentState == StanGry::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
                currentState = StanGry::Menu;
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == StanGry::Menu)
            menu.draw(window);
        else if (currentState == StanGry::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}
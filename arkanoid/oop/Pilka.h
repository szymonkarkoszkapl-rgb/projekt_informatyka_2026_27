#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;
public:
    Pilka(float startX, float startY, float startVx, float startVy, float r) {
        x = startX;
        y = startY;
        vx = startVx;
        vy = startVy;
        radius = r;

        shape.setRadius(radius);
        shape.setOrigin({ radius, radius });
        shape.setPosition({ x, y });
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({ x, y });
    }

    void reset(sf::Vector2f pozycja, sf::Vector2f predkosc) {
        x = pozycja.x;
        y = pozycja.y;
        vx = predkosc.x;
        vy = predkosc.y;
        shape.setPosition({ x, y });
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height) {
        if (x - radius <= 0) {
            x = radius;
            bounceX();
            std::cout << "ODBICIE: lewa sciana\n";
        }
        if (x + radius >= width) {
            x = width - radius;
            bounceX();
            std::cout << "ODBICIE: prawa sciana\n";
        }
        if (y - radius <= 0) {
            y = radius;
            bounceY();
            std::cout << "ODBICIE: sufit\n";
        }
        shape.setPosition({ x, y });
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();
        float gora = palY - palH / 2;

        bool nadPaletka = x >= palX - palW / 2 && x <= palX + palW / 2;
        bool dotyka = (y + radius) >= gora && (y - radius) < gora;

        if (nadPaletka && dotyka) {
            vy = -std::abs(vy);
            y = gora - radius;
            shape.setPosition({ x, y });
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};

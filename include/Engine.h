#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "TextureManager.h"
#include "Ship.h"
#include "Planet.h"
#include "Collision.h"

class Engine {
public:
    Engine();
    void start();

private:
    void input();
    void collision();
    void update(float dt);
    void draw();
    void generatePlanets();
    int randomPlanetCount();

    sf::RenderWindow m_window;
    sf::Sprite m_background;
    sf::Sprite m_gameOverSprite;

    Ship m_ship;
    std::vector<Planet> m_planets;
    int m_currentPlanet;
    bool m_inSolarSystem;
    bool m_gameOver;
};

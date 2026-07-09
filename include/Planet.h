#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "Bunker.h"
#include "Fuel.h"
#include "Bullet.h"

class Planet {
public:
    Planet(sf::Vector2f pos, float rad);

    const sf::VertexArray& getTerrain() const { return m_terrain; }
    const sf::Sprite& getSprite() const { return m_sprite; }

    sf::Vector2f randomCoordTerrain1();
    sf::Vector2f randomCoordTerrain2();

    std::vector<Bunker>& getBunkers() { return m_bunkers; }
    std::vector<Bunker>& getBunkers2() { return m_bunkers2; }
    std::vector<Fuel>& getFuels() { return m_fuels; }
    std::vector<Fuel>& getFuels2() { return m_fuels2; }
    std::vector<Bullet>& getBbullets() { return m_bbullets; }
    std::vector<Bullet>& getBbullets2() { return m_bbullets2; }

    void update(float dt);

    int randomCount1() { return rand() % 3 + 1; }
    int randomCount2() { return rand() % 3 + 1; }

private:
    sf::VertexArray m_terrain;
    sf::Sprite m_sprite;
    std::vector<Bunker> m_bunkers;
    std::vector<Bunker> m_bunkers2;
    std::vector<Fuel> m_fuels;
    std::vector<Fuel> m_fuels2;
    std::vector<Bullet> m_bbullets;
    std::vector<Bullet> m_bbullets2;
};

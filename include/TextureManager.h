#pragma once
#include <SFML/Graphics.hpp>

class TextureManager {
public:
    static TextureManager& instance();

    bool loadAllTextures();

    const sf::Texture& getBullet() const;
    const sf::Texture& getBunker1() const;
    const sf::Texture& getBunker2() const;
    const sf::Texture& getFuel1() const;
    const sf::Texture& getFuel2() const;
    const sf::Texture& getPlanet() const;
    const sf::Texture& getGameOver() const;
    const sf::Texture& getHeart() const;
    const sf::Texture& getShip() const;
    const sf::Texture& getBackground() const;

private:
    TextureManager() = default;

    sf::Texture m_bullet;
    sf::Texture m_bunker1;
    sf::Texture m_bunker2;
    sf::Texture m_fuel1;
    sf::Texture m_fuel2;
    sf::Texture m_planet;
    sf::Texture m_gameOver;
    sf::Texture m_heart;
    sf::Texture m_ship;
    sf::Texture m_background;
};

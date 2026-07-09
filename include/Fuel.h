#pragma once
#include <SFML/Graphics.hpp>

class Fuel {
public:
    explicit Fuel(sf::Vector2f pos);

    const sf::Sprite& getSprite() const { return m_sprite; }
    const sf::Sprite& getSprite2() const { return m_sprite2; }

private:
    sf::Vector2f m_position;
    sf::Sprite m_sprite;
    sf::Sprite m_sprite2;
};

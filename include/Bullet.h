#pragma once
#include <SFML/Graphics.hpp>

enum class Direction {
    Up, Down, Left, Right, Rand1, Rand2
};

class Bullet {
public:
    Bullet(sf::Vector2f pos, Direction dir);

    const sf::Sprite& getSprite() const { return m_sprite; }
    sf::Vector2f getPosition() const { return m_position; }
    void update(float dt);

private:
    sf::Sprite m_sprite;
    sf::Vector2f m_position;
    float m_speed;
    Direction m_dir;
};

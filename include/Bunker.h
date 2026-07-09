#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "Bullet.h"

class Bunker {
public:
    Bunker(sf::Vector2f pos, float rot);

    const sf::Sprite& getSprite() const { return m_sprite; }
    const sf::Sprite& getSprite2() const { return m_sprite2; }
    sf::Vector2f getPosition() const { return m_position; }
    int getHealth() const { return m_health; }
    void decreaseHealth() { --m_health; }

    Direction randomDir();
    void update(float dt, std::vector<Bullet>& bbullets);
    void update2(float dt, std::vector<Bullet>& bbullets2);

private:
    int m_health;
    float m_rotation;
    sf::Vector2f m_position;
    sf::Sprite m_sprite;
    sf::Sprite m_sprite2;

    float m_shootTime;
    float m_cooldown;
    float m_shootTime2;
    float m_cooldown2;

    std::vector<Direction> m_directions;
};

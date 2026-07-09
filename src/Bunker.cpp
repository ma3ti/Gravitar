#include "Bunker.h"
#include "TextureManager.h"
#include <cstdlib>

Bunker::Bunker(sf::Vector2f pos, float rot)
    : m_position(pos)
    , m_rotation(rot)
    , m_health(3)
    , m_shootTime(0.f)
    , m_cooldown(2.f)
    , m_shootTime2(0.f)
    , m_cooldown2(2.5f)
{
    m_sprite.setTexture(TextureManager::instance().getBunker1());
    m_sprite.setPosition(pos);
    m_sprite.setScale(0.4f, 0.4f);
    m_sprite.setOrigin(135.f, 135.f);
    m_sprite.setRotation(rot);

    m_sprite2.setTexture(TextureManager::instance().getBunker2());
    m_sprite2.setPosition(pos);
    m_sprite2.setScale(0.35f, 0.35f);
    m_sprite2.setOrigin(150.f, 150.f);
    m_sprite2.setRotation(rot);

    m_directions = { Direction::Up, Direction::Rand1, Direction::Rand2 };
}

Direction Bunker::randomDir() {
    return m_directions[rand() % m_directions.size()];
}

void Bunker::update(float dt, std::vector<Bullet>& bbullets) {
    m_shootTime += dt;
    if (m_shootTime >= m_cooldown) {
        bbullets.emplace_back(m_position, randomDir());
        m_shootTime = 0.f;
    }
}

void Bunker::update2(float dt, std::vector<Bullet>& bbullets2) {
    m_shootTime2 += dt;
    if (m_shootTime2 >= m_cooldown2) {
        bbullets2.emplace_back(m_position, Direction::Up);
        m_shootTime2 = 0.f;
    }
}

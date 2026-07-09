#include "Bullet.h"
#include "TextureManager.h"

Bullet::Bullet(sf::Vector2f pos, Direction dir)
    : m_position(pos)
    , m_dir(dir)
    , m_speed(400.f)
{
    m_sprite.setTexture(TextureManager::instance().getBullet());
    m_sprite.setScale(0.01f, 0.01f);
}

void Bullet::update(float dt) {
    switch (m_dir) {
        case Direction::Up:    m_position.y -= m_speed * dt; break;
        case Direction::Down:  m_position.y += m_speed * dt; break;
        case Direction::Left:  m_position.x -= m_speed * dt; break;
        case Direction::Right: m_position.x += m_speed * dt; break;
        case Direction::Rand1:
            m_position.x += m_speed * dt;
            m_position.y -= m_speed * dt;
            break;
        case Direction::Rand2:
            m_position.x -= m_speed * dt;
            m_position.y -= m_speed * dt;
            break;
    }
    m_sprite.setPosition(m_position);
}

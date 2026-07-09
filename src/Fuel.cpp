#include "Fuel.h"
#include "TextureManager.h"

Fuel::Fuel(sf::Vector2f pos)
    : m_position(pos)
{
    m_sprite.setTexture(TextureManager::instance().getFuel1());
    m_sprite.setPosition(pos);
    m_sprite.setScale(0.2f, 0.2f);
    m_sprite.setOrigin(148.f, 85.5f);

    m_sprite2.setTexture(TextureManager::instance().getFuel2());
    m_sprite2.setPosition(pos);
    m_sprite2.setScale(0.15f, 0.15f);
    m_sprite2.setOrigin(112.5f, 112.5f);
}

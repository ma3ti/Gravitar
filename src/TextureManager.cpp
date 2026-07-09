#include "TextureManager.h"

TextureManager& TextureManager::instance() {
    static TextureManager inst;
    return inst;
}

bool TextureManager::loadAllTextures() {
    auto load = [](sf::Texture& tex, const std::string& file) -> bool {
        if (!tex.loadFromFile(file)) return false;
        tex.setSmooth(true);
        return true;
    };

    if (!load(m_bullet, "proiettile.jpg")) return false;
    if (!load(m_bunker1, "bunker1.png")) return false;
    if (!load(m_bunker2, "bunker2.png")) return false;
    if (!load(m_fuel1, "fuel1.png")) return false;
    if (!load(m_fuel2, "fuel2.png")) return false;
    if (!load(m_planet, "Planet.png")) return false;
    if (!load(m_gameOver, "gameover.png")) return false;
    if (!load(m_heart, "heart.png")) return false;
    if (!load(m_ship, "ship.png")) return false;
    if (!load(m_background, "sfondo.jpg")) return false;
    return true;
}

const sf::Texture& TextureManager::getBullet() const { return m_bullet; }
const sf::Texture& TextureManager::getBunker1() const { return m_bunker1; }
const sf::Texture& TextureManager::getBunker2() const { return m_bunker2; }
const sf::Texture& TextureManager::getFuel1() const { return m_fuel1; }
const sf::Texture& TextureManager::getFuel2() const { return m_fuel2; }
const sf::Texture& TextureManager::getPlanet() const { return m_planet; }
const sf::Texture& TextureManager::getGameOver() const { return m_gameOver; }
const sf::Texture& TextureManager::getHeart() const { return m_heart; }
const sf::Texture& TextureManager::getShip() const { return m_ship; }
const sf::Texture& TextureManager::getBackground() const { return m_background; }

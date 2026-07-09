#include "Ship.h"
#include "TextureManager.h"
#include <algorithm>

Ship::Ship()
    : m_speed(300.f)
    , m_position(sf::VideoMode::getDesktopMode().width - 100.f, sf::VideoMode::getDesktopMode().height / 2.f)
    , m_upPressed(false)
    , m_downPressed(false)
    , m_leftPressed(false)
    , m_rightPressed(false)
    , m_firePressed(false)
    , m_tractorPressed(false)
    , m_cooldown(0.35f)
    , m_shootTime(0.f)
    , m_dir(Direction::Up)
    , m_health(3)
    , m_fuelSize(200.f, 50.f)
    , m_score(0)
{
    m_sprite.setTexture(TextureManager::instance().getShip());
    m_sprite.setOrigin(64.f, 64.f);
    m_sprite.setScale(0.5f, 0.5f);

    m_heartSprite.setTexture(TextureManager::instance().getHeart());
    m_heartSprite.setScale(0.2f, 0.2f);

    float hx = 0.f;
    for (int i = 0; i < 3; ++i) {
        hx += 100.f;
        m_hearts.push_back(m_heartSprite);
        m_hearts.back().setPosition(sf::VideoMode::getDesktopMode().width - 1.1f * hx, 10.f);
    }

    m_fuelBar.setPosition(10.f, 50.f);
    m_fuelBar.setSize(sf::Vector2f(200.f, 50.f));
    m_fuelBar.setFillColor(sf::Color::Black);
    m_fuelBar.setOutlineThickness(2);

    m_fuelFill.setPosition(10.f, 50.f);
    m_fuelFill.setSize(m_fuelSize);
    m_fuelFill.setFillColor(sf::Color::Magenta);
    m_fuelFill.setOutlineThickness(2);

    m_scoreStream << m_score;
    m_scoreText.setString(m_scoreStream.str());
    m_font.loadFromFile("arial.ttf");
    m_scoreText.setFont(m_font);
    m_scoreText.setPosition(sf::VideoMode::getDesktopMode().width / 2.f, 50.f);
    m_scoreText.setCharacterSize(40);
}

void Ship::update(float dt) {
    if (m_upPressed)    m_position.y -= m_speed * dt;
    if (m_downPressed)  m_position.y += m_speed * dt;
    if (m_leftPressed)  m_position.x -= m_speed * dt;
    if (m_rightPressed) m_position.x += m_speed * dt;

    m_sprite.setPosition(m_position);

    m_shootTime += dt;
    if (m_firePressed && m_shootTime >= m_cooldown) {
        m_bullets.emplace_back(m_position, m_dir);
        m_shootTime = 0.f;
    }

    for (auto& bullet : m_bullets) {
        bullet.update(dt);
    }

    // The tractor beam's geometry and appearance are managed in
    // Engine::collision(), where the terrain below the ship is known.

    m_scoreStream.str("");
    m_scoreStream << m_score;
    m_scoreText.setString(m_scoreStream.str());
}

void Ship::updateFuel(float dt) {
    if (m_fuelSize.x >= 0.f) {
        m_fuelSize.x -= dt * 5.f;
        m_fuelFill.setSize(m_fuelSize);
    }
}

void Ship::resetHealth() {
    m_health = 3;
    m_hearts.clear();
    float hx = 0.f;
    for (int i = 0; i < 3; ++i) {
        hx += 100.f;
        m_hearts.push_back(m_heartSprite);
        m_hearts.back().setPosition(sf::VideoMode::getDesktopMode().width - 1.1f * hx, 10.f);
    }
}

void Ship::resetFuel() {
    m_fuelSize.x = 200.f;
    m_fuelFill.setSize(m_fuelSize);
}

void Ship::addFuel1() {
    m_fuelSize.x = std::min(m_fuelSize.x + 30.f, 200.f);
    m_fuelFill.setSize(m_fuelSize);
}

void Ship::addFuel2() {
    m_fuelSize.x = std::min(m_fuelSize.x + 50.f, 200.f);
    m_fuelFill.setSize(m_fuelSize);
}

void Ship::addScore1() { m_score += 50; }
void Ship::addScore2() { m_score += 40; }
void Ship::addScore3() { m_score += 100; }
void Ship::addScore4() { m_score += 200; }
void Ship::resetScore() { m_score = 0; }

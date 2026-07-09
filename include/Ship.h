#pragma once
#include <vector>
#include <sstream>
#include <SFML/Graphics.hpp>
#include "Bullet.h"

class Ship {
public:
    Ship();

    const sf::Sprite& getSprite() const { return m_sprite; }
    sf::Vector2f getPosition() const { return m_position; }

    void moveUp()    { m_upPressed = true; m_sprite.setRotation(0.f); m_dir = Direction::Up; }
    void moveDown()  { m_downPressed = true; m_sprite.setRotation(180.f); m_dir = Direction::Down; }
    void moveLeft()  { m_leftPressed = true; m_sprite.setRotation(270.f); m_dir = Direction::Left; }
    void moveRight() { m_rightPressed = true; m_sprite.setRotation(90.f); m_dir = Direction::Right; }
    void stopUp()    { m_upPressed = false; }
    void stopDown()  { m_downPressed = false; }
    void stopLeft()  { m_leftPressed = false; }
    void stopRight() { m_rightPressed = false; }

    void firePressed()   { m_firePressed = true; }
    void fireReleased()  { m_firePressed = false; }
    void tractorPressed()  { m_tractorPressed = true; }
    void tractorReleased() { m_tractorPressed = false; }

    std::vector<Bullet>& getBullets() { return m_bullets; }
    const std::vector<Bullet>& getBullets() const { return m_bullets; }

    void update(float dt);
    void updateFuel(float dt);

    void setPosition(sf::Vector2f pos) { m_position = pos; }

    int getHealth() const { return m_health; }
    void decreaseHealth() { --m_health; }
    void resetHealth();
    std::vector<sf::Sprite>& getHearts() { return m_hearts; }
    const std::vector<sf::Sprite>& getHearts() const { return m_hearts; }

    float getFuelSizeX() const { return m_fuelSize.x; }
    void addFuel1();
    void addFuel2();
    void resetFuel();
    const sf::RectangleShape& getFuelBar() const { return m_fuelBar; }
    const sf::RectangleShape& getFuelFill() const { return m_fuelFill; }

    sf::RectangleShape& getTractorBeam() { return m_tractorBeam; }
    bool isTractorActive() const { return m_tractorPressed; }

    const sf::Text& getScoreText() const { return m_scoreText; }
    void addScore1();
    void addScore2();
    void addScore3();
    void addScore4();
    void resetScore();

private:
    float m_speed;
    sf::Vector2f m_position;
    sf::Sprite m_sprite;

    bool m_upPressed;
    bool m_downPressed;
    bool m_leftPressed;
    bool m_rightPressed;
    bool m_firePressed;
    bool m_tractorPressed;

    float m_cooldown;
    float m_shootTime;
    Direction m_dir;
    std::vector<Bullet> m_bullets;

    int m_health;
    sf::Sprite m_heartSprite;
    std::vector<sf::Sprite> m_hearts;

    sf::RectangleShape m_fuelBar;
    sf::RectangleShape m_fuelFill;
    sf::Vector2f m_fuelSize;

    sf::RectangleShape m_tractorBeam;

    sf::Text m_scoreText;
    sf::Font m_font;
    int m_score;
    std::ostringstream m_scoreStream;
};

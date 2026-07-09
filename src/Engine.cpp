#include "Engine.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <vector>

Engine::Engine() {
    // The game logic positions everything using the desktop resolution, so we
    // keep that as the fixed "world" size and render it through an sf::View.
    const float worldW = static_cast<float>(sf::VideoMode::getDesktopMode().width);
    const float worldH = static_cast<float>(sf::VideoMode::getDesktopMode().height);

    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;

    // A resizable windowed window is far more reliable than true fullscreen on
    // modern macOS (where sf::Style::Fullscreen often fails to present). The
    // fixed View maps the desktop-sized world into the window at any size, so
    // the whole game stays visible and correctly laid out.
    m_window.create(
        sf::VideoMode(static_cast<unsigned>(worldW * 0.8f),
                      static_cast<unsigned>(worldH * 0.8f)),
        "Gravitar", sf::Style::Default, settings);
    m_window.setView(sf::View(sf::FloatRect(0.f, 0.f, worldW, worldH)));
    m_window.requestFocus();

    m_background.setTexture(TextureManager::instance().getBackground());
    m_background.setScale(
        worldW / m_background.getLocalBounds().width,
        worldH / m_background.getLocalBounds().height);

    m_gameOverSprite.setTexture(TextureManager::instance().getGameOver());
    sf::Vector2f gameSize(worldW, worldH);
    m_gameOverSprite.setScale(
        gameSize.x / m_gameOverSprite.getLocalBounds().width,
        gameSize.y / m_gameOverSprite.getLocalBounds().height);

    m_gameOver = false;
    m_inSolarSystem = true;
    m_currentPlanet = 0;

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    generatePlanets();
}

void Engine::start() {
    sf::Clock clock;
    while (m_window.isOpen()) {
        // Pumping the event queue every frame is required for the window to
        // stay responsive and to actually present on macOS.
        sf::Event event;
        while (m_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                m_window.close();
            } else if (event.type == sf::Event::Resized) {
                // Keep the whole game world mapped into the resized window.
                m_window.setView(sf::View(sf::FloatRect(
                    0.f, 0.f,
                    static_cast<float>(sf::VideoMode::getDesktopMode().width),
                    static_cast<float>(sf::VideoMode::getDesktopMode().height))));
            }
        }

        sf::Time dt = clock.restart();
        input();
        collision();
        update(dt.asSeconds());
        draw();
    }
}

void Engine::input() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        m_window.close();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))    m_ship.moveUp();    else m_ship.stopUp();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  m_ship.moveDown();  else m_ship.stopDown();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  m_ship.moveLeft();  else m_ship.stopLeft();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) m_ship.moveRight(); else m_ship.stopRight();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) m_ship.firePressed(); else m_ship.fireReleased();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) m_ship.tractorPressed(); else m_ship.tractorReleased();

    if (m_gameOver && sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
        m_planets.clear();
        m_ship.resetFuel();
        m_ship.resetScore();
        m_ship.setPosition(sf::Vector2f(
            sf::VideoMode::getDesktopMode().width - 100.f,
            sf::VideoMode::getDesktopMode().height / 2.f));
        m_ship.resetHealth();
        generatePlanets();
        m_currentPlanet = 0;
        m_inSolarSystem = true;
        m_gameOver = false;
    }
}

void Engine::collision() {
    if (m_inSolarSystem) {
        for (int i = 0; i < static_cast<int>(m_planets.size()); ++i) {
            if (m_ship.getSprite().getGlobalBounds().intersects(
                m_planets[i].getSprite().getGlobalBounds())) {
                m_currentPlanet = i;
                m_inSolarSystem = false;
                m_ship.setPosition(sf::Vector2f(
                    sf::VideoMode::getDesktopMode().width / 2.f,
                    sf::VideoMode::getDesktopMode().height / 6.f));
                break;
            }
        }

        sf::Vector2f pos = m_ship.getPosition();
        sf::Vector2f screen(
            sf::VideoMode::getDesktopMode().width,
            sf::VideoMode::getDesktopMode().height);
        if (pos.x > screen.x)
            m_ship.setPosition(sf::Vector2f(0.f, pos.y));
        else if (pos.x < 0.f)
            m_ship.setPosition(sf::Vector2f(screen.x, pos.y));
        else if (pos.y < 0.f)
            m_ship.setPosition(sf::Vector2f(pos.x, screen.y));
        else if (pos.y > screen.y)
            m_ship.setPosition(sf::Vector2f(pos.x, 0.f));
    } else {
        auto& bullets = m_ship.getBullets();
        auto& bunkers = m_planets[m_currentPlanet].getBunkers();
        auto& bunkers2 = m_planets[m_currentPlanet].getBunkers2();
        auto& bbullets = m_planets[m_currentPlanet].getBbullets();
        auto& bbullets2 = m_planets[m_currentPlanet].getBbullets2();
        auto& hearts = m_ship.getHearts();
        auto& fuels = m_planets[m_currentPlanet].getFuels();
        auto& fuels2 = m_planets[m_currentPlanet].getFuels2();
        auto& terrain = m_planets[m_currentPlanet].getTerrain();
        auto& tractorBeam = m_ship.getTractorBeam();

        sf::Vector2f screen(
            sf::VideoMode::getDesktopMode().width,
            sf::VideoMode::getDesktopMode().height);

        sf::Vector2f shipPos = m_ship.getPosition();

        if (shipPos.x > screen.x) {
            m_ship.setPosition(sf::Vector2f(0.f, shipPos.y));
        } else if (shipPos.x < 0.f) {
            m_ship.setPosition(sf::Vector2f(screen.x, shipPos.y));
        } else {
            bool found = false;
            sf::Vector2f p0, p1;

            for (int i = 0; i < 16 && !found; ++i) {
                if (shipPos.x >= terrain[i].position.x &&
                    shipPos.x <= terrain[i + 1].position.x) {
                    p0 = terrain[i].position;
                    p1 = terrain[i + 1].position;
                    found = true;
                }
            }

            if (found) {
                float m = (p1.y - p0.y) / (p1.x - p0.x);
                float q = (p1.x * p0.y - p0.x * p1.y) / (p1.x - p0.x);

                if (shipPos.x * m + q < shipPos.y) {
                    m_ship.decreaseHealth();
                    m_ship.setPosition(sf::Vector2f(screen.x / 2.f, screen.y / 6.f));

                    if (!hearts.empty()) {
                        hearts.erase(hearts.begin());
                    }

                    if (m_ship.getHealth() <= 0) {
                        m_gameOver = true;
                    }
                }

                // Tractor beam: a wide vertical column reaching from the ship
                // down to the ground directly below it. Set it up here (where we
                // know both the ship position and the terrain) so the fuel check
                // further down uses an up-to-date beam.
                if (m_ship.isTractorActive()) {
                    float groundY = m * shipPos.x + q;
                    float beamLength = std::max(0.f, groundY - shipPos.y);
                    const float beamWidth = 60.f;
                    tractorBeam.setRotation(0.f);
                    tractorBeam.setOrigin(beamWidth / 2.f, 0.f);
                    tractorBeam.setSize(sf::Vector2f(beamWidth, beamLength));
                    tractorBeam.setPosition(shipPos);
                    tractorBeam.setFillColor(sf::Color(255, 0, 0, 90));
                    tractorBeam.setOutlineThickness(2.f);
                    tractorBeam.setOutlineColor(sf::Color::Red);
                }
            }
        }

        for (int j = 0; j < static_cast<int>(bullets.size()); ++j) {
            bool foundSeg = false;
            sf::Vector2f tp0, tp1;

            for (int i = 0; i < 16 && !foundSeg; ++i) {
                if (bullets[j].getPosition().x >= terrain[i].position.x &&
                    bullets[j].getPosition().x <= terrain[i + 1].position.x) {
                    tp0 = terrain[i].position;
                    tp1 = terrain[i + 1].position;
                    foundSeg = true;
                }
            }

            if (foundSeg) {
                float m1 = (tp1.y - tp0.y) / (tp1.x - tp0.x);
                float q1 = (tp1.x * tp0.y - tp0.x * tp1.y) / (tp1.x - tp0.x);

                if (bullets[j].getSprite().getPosition().x * m1 + q1 <
                    bullets[j].getSprite().getPosition().y) {
                    bullets.erase(bullets.begin() + j);
                    --j;
                }
            }
        }

        for (int i = 0; i < static_cast<int>(bullets.size()); ++i) {
            bool alive = true;
            for (int j = 0; j < static_cast<int>(bunkers.size()) && alive; ++j) {
                if (Collision::PixelPerfectTest(bunkers[j].getSprite(), bullets[i].getSprite())) {
                    bunkers[j].decreaseHealth();
                    bullets.erase(bullets.begin() + i);
                    --i;

                    if (bunkers[j].getHealth() <= 0) {
                        bunkers.erase(bunkers.begin() + j);
                        --j;
                        m_ship.addScore1();
                    }
                    alive = false;
                }
            }
            if (alive) {
                auto bpos = bullets[i].getSprite().getPosition();
                if (bpos.x < 0.f || bpos.x > screen.x ||
                    bpos.y < 0.f || bpos.y > screen.y) {
                    bullets.erase(bullets.begin() + i);
                    --i;
                }
            }
        }

        for (int i = 0; i < static_cast<int>(bullets.size()); ++i) {
            bool alive = true;
            for (int j = 0; j < static_cast<int>(bunkers2.size()) && alive; ++j) {
                if (Collision::PixelPerfectTest(bunkers2[j].getSprite(), bullets[i].getSprite())) {
                    bunkers2[j].decreaseHealth();
                    bullets.erase(bullets.begin() + i);
                    --i;

                    if (bunkers2[j].getHealth() <= 0) {
                        bunkers2.erase(bunkers2.begin() + j);
                        --j;
                        m_ship.addScore2();
                    }
                    alive = false;
                }
            }
            if (alive) {
                auto bpos = bullets[i].getSprite().getPosition();
                if (bpos.x < 0.f || bpos.x > screen.x ||
                    bpos.y < 0.f || bpos.y > screen.y) {
                    bullets.erase(bullets.begin() + i);
                    --i;
                }
            }
        }

        for (int i = 0; i < static_cast<int>(bbullets.size()); ++i) {
            bool alive = true;
            for (int j = 0; j < static_cast<int>(bunkers.size()) && alive; ++j) {
                if (Collision::PixelPerfectTest(m_ship.getSprite(), bbullets[i].getSprite())) {
                    m_ship.decreaseHealth();

                    if (!hearts.empty()) {
                        hearts.erase(hearts.begin());
                    }

                    bbullets.erase(bbullets.begin() + i);
                    --i;

                    if (m_ship.getHealth() <= 0) {
                        m_gameOver = true;
                    }
                    alive = false;
                }
            }
            if (alive) {
                auto bpos = bbullets[i].getSprite().getPosition();
                if (bpos.x < 0.f || bpos.x > screen.x ||
                    bpos.y < 0.f || bpos.y > screen.y) {
                    bbullets.erase(bbullets.begin() + i);
                    --i;
                }
            }
        }

        for (int i = 0; i < static_cast<int>(bbullets2.size()); ++i) {
            bool alive = true;
            for (int j = 0; j < static_cast<int>(bunkers2.size()) && alive; ++j) {
                if (Collision::PixelPerfectTest(m_ship.getSprite(), bbullets2[i].getSprite())) {
                    m_ship.decreaseHealth();

                    if (!hearts.empty()) {
                        hearts.erase(hearts.begin());
                    }

                    bbullets2.erase(bbullets2.begin() + i);
                    --i;

                    if (m_ship.getHealth() <= 0) {
                        m_gameOver = true;
                    }
                    alive = false;
                }
            }
            if (alive) {
                auto bpos = bbullets2[i].getSprite().getPosition();
                if (bpos.x < 0.f || bpos.x > screen.x ||
                    bpos.y < 0.f || bpos.y > screen.y) {
                    bbullets2.erase(bbullets2.begin() + i);
                    --i;
                }
            }
        }

        for (int j = 0; j < static_cast<int>(bbullets.size()); ++j) {
            bool foundSeg = false;
            sf::Vector2f tp0, tp1;

            for (int i = 0; i < 16 && !foundSeg; ++i) {
                if (bbullets[j].getPosition().x >= terrain[i].position.x &&
                    bbullets[j].getPosition().x <= terrain[i + 1].position.x) {
                    tp0 = terrain[i].position;
                    tp1 = terrain[i + 1].position;
                    foundSeg = true;
                }
            }

            if (foundSeg) {
                float m1 = (tp1.y - tp0.y) / (tp1.x - tp0.x);
                float q1 = (tp1.x * tp0.y - tp0.x * tp1.y) / (tp1.x - tp0.x);

                if (bbullets[j].getSprite().getPosition().x * m1 + q1 <
                    bbullets[j].getSprite().getPosition().y) {
                    bbullets.erase(bbullets.begin() + j);
                    --j;
                }
            }
        }

        if (m_ship.isTractorActive()) {
            for (int i = 0; i < static_cast<int>(fuels.size()); ++i) {
                if (tractorBeam.getGlobalBounds().intersects(
                    fuels[i].getSprite().getGlobalBounds())) {
                    m_ship.addFuel1();
                    fuels.erase(fuels.begin() + i);
                    --i;
                }
            }

            for (int i = 0; i < static_cast<int>(fuels2.size()); ++i) {
                if (tractorBeam.getGlobalBounds().intersects(
                    fuels2[i].getSprite2().getGlobalBounds())) {
                    m_ship.addFuel2();
                    fuels2.erase(fuels2.begin() + i);
                    --i;
                }
            }
        }

        if (m_ship.getFuelSizeX() <= 0.f) {
            m_gameOver = true;
        }

        if (m_ship.getPosition().y <= 0.f) {
            m_inSolarSystem = true;
        }
    }

    if (!m_planets.empty()) {
        auto& bunkers = m_planets[m_currentPlanet].getBunkers();
        auto& bunkers2 = m_planets[m_currentPlanet].getBunkers2();

        if (bunkers.empty() && bunkers2.empty()) {
            m_inSolarSystem = true;
            m_planets.erase(m_planets.begin() + m_currentPlanet);
            m_currentPlanet = 0;
            m_ship.addScore3();
        }
    }
}

void Engine::update(float dt) {
    m_ship.update(dt);

    if (m_planets.empty()) {
        generatePlanets();
        m_ship.addScore4();
    }

    if (!m_inSolarSystem) {
        m_planets[m_currentPlanet].update(dt);
        m_ship.updateFuel(dt);
    }

    if (m_inSolarSystem) {
        m_ship.getBullets().clear();
    }
}

void Engine::draw() {
    m_window.clear(sf::Color::Black);

    if (m_inSolarSystem) {
        m_window.draw(m_background);
        m_window.draw(m_ship.getScoreText());
        m_window.draw(m_ship.getSprite());

        for (auto& planet : m_planets) {
            m_window.draw(planet.getSprite());
        }

        m_window.draw(m_ship.getFuelBar());
        m_window.draw(m_ship.getFuelFill());

        for (auto& heart : m_ship.getHearts()) {
            m_window.draw(heart);
        }
    } else {
        m_window.draw(m_background);
        m_window.draw(m_ship.getScoreText());
        m_window.draw(m_ship.getSprite());
        m_window.draw(m_planets[m_currentPlanet].getTerrain());

        for (auto& bullet : m_ship.getBullets()) {
            m_window.draw(bullet.getSprite());
        }

        for (auto& bunker : m_planets[m_currentPlanet].getBunkers()) {
            m_window.draw(bunker.getSprite());
        }

        for (auto& bunker : m_planets[m_currentPlanet].getBunkers2()) {
            m_window.draw(bunker.getSprite2());
        }

        for (auto& fuel : m_planets[m_currentPlanet].getFuels()) {
            m_window.draw(fuel.getSprite());
        }

        for (auto& fuel : m_planets[m_currentPlanet].getFuels2()) {
            m_window.draw(fuel.getSprite2());
        }

        for (auto& bullet : m_planets[m_currentPlanet].getBbullets()) {
            m_window.draw(bullet.getSprite());
        }

        for (auto& bullet : m_planets[m_currentPlanet].getBbullets2()) {
            m_window.draw(bullet.getSprite());
        }

        for (auto& heart : m_ship.getHearts()) {
            m_window.draw(heart);
        }

        m_window.draw(m_ship.getFuelBar());
        m_window.draw(m_ship.getFuelFill());

        if (m_ship.isTractorActive()) {
            m_window.draw(m_ship.getTractorBeam());
        }

        if (m_gameOver) {
            m_window.clear(sf::Color::Black);
            m_window.draw(m_gameOverSprite);
        }
    }

    m_window.display();
}

void Engine::generatePlanets() {
    int count = randomPlanetCount();
    std::vector<float> coordX, coordY;

    for (int t = 0; t < count; ++t) {
        float x = static_cast<float>(
            rand() % (3 * sf::VideoMode::getDesktopMode().width / 5) + 100);
        bool overlap = false;
        for (int t1 = 0; t1 < t; ++t1) {
            if (std::abs(x - coordX[t1]) < 50.f) {
                overlap = true;
                break;
            }
        }
        if (!overlap) coordX.push_back(x);
        else --t;
    }

    for (int t = 0; t < count; ++t) {
        float y = static_cast<float>(
            rand() % (4 * sf::VideoMode::getDesktopMode().height / 5) + 100);
        bool overlap = false;
        for (int t1 = 0; t1 < t; ++t1) {
            if (std::abs(y - coordY[t1]) < 50.f) {
                overlap = true;
                break;
            }
        }
        if (!overlap) coordY.push_back(y);
        else --t;
    }

    for (int i = 0; i < count; ++i) {
        m_planets.emplace_back(sf::Vector2f(coordX[i], coordY[i]), 100.f);
    }
}

int Engine::randomPlanetCount() {
    return rand() % 5 + 3;
}

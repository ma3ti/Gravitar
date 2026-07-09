#include "Planet.h"
#include "TextureManager.h"
#include <cmath>
#include <cstdlib>
#include <vector>

static constexpr float PI = 3.14159265f;

Planet::Planet(sf::Vector2f pos, float rad) {
    sf::Vector2i screenDim(sf::VideoMode::getDesktopMode().width,
                           sf::VideoMode::getDesktopMode().height);

    sf::VertexArray line(sf::LineStrip, 17);
    float yBase = screenDim.y - 200.f;

    float heights[16];
    for (int i = 0; i < 16; ++i) {
        heights[i] = static_cast<float>(rand() % 200 - 100);
    }

    line[0].position = sf::Vector2f(0.f, yBase);
    float step = 0.f;
    for (int j = 1; j <= 16; ++j) {
        step += screenDim.x / 16.f;
        line[j].position = sf::Vector2f(step, yBase - heights[j - 1]);
    }
    m_terrain = line;

    int b = randomCount1();
    int c = randomCount2();
    int n = b + c;

    std::vector<int> indices;
    for (int t = 0; t < n; ++t) {
        int idx = rand() % 15 + 1;
        bool dup = false;
        for (int t1 = 0; t1 < t; ++t1) {
            if (idx == indices[t1]) { dup = true; break; }
        }
        if (!dup) indices.push_back(idx);
        else --t;
    }

    for (int i = 0; i < b; ++i) {
        float ex = (m_terrain[indices[i]].position.x + m_terrain[indices[i] + 1].position.x) / 2.f;
        float ey = (m_terrain[indices[i]].position.y + m_terrain[indices[i] + 1].position.y) / 2.f;
        float m = (m_terrain[indices[i] + 1].position.y - m_terrain[indices[i]].position.y)
                / (m_terrain[indices[i] + 1].position.x - m_terrain[indices[i]].position.x);
        float angle = std::atan(m) * 180.f / PI;
        m_bunkers.emplace_back(sf::Vector2f(ex, ey), angle);
    }

    for (int i = b; i < b + c; ++i) {
        float ex = (m_terrain[indices[i]].position.x + m_terrain[indices[i] + 1].position.x) / 2.f;
        float ey = (m_terrain[indices[i]].position.y + m_terrain[indices[i] + 1].position.y) / 2.f;
        float m = (m_terrain[indices[i] + 1].position.y - m_terrain[indices[i]].position.y)
                / (m_terrain[indices[i] + 1].position.x - m_terrain[indices[i]].position.x);
        float angle = std::atan(m) * 180.f / PI;
        m_bunkers2.emplace_back(sf::Vector2f(ex, ey), angle);
    }

    m_fuels.emplace_back(randomCoordTerrain1());
    m_fuels2.emplace_back(randomCoordTerrain2());

    m_sprite.setPosition(pos);
    m_sprite.setScale(0.3f, 0.3f);
    m_sprite.setTexture(TextureManager::instance().getPlanet());
}

sf::Vector2f Planet::randomCoordTerrain1() {
    int i = rand() % 8;
    return m_terrain[i].position;
}

sf::Vector2f Planet::randomCoordTerrain2() {
    int i = rand() % 8 + 8;
    return sf::Vector2f(m_terrain[i].position.x, m_terrain[i].position.y - 30.f);
}

void Planet::update(float dt) {
    for (auto& bunker : m_bunkers) {
        bunker.update(dt, m_bbullets);
    }
    for (auto& bunker : m_bunkers2) {
        bunker.update2(dt, m_bbullets2);
    }
    for (auto& bullet : m_bbullets) {
        bullet.update(dt);
    }
    for (auto& bullet : m_bbullets2) {
        bullet.update(dt);
    }
}

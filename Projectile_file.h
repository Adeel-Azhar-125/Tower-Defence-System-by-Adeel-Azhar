#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

//  Projectile — simple bullet/projectile flying to a target
class Projectile
{
public:
    enum class Kind
    {
        CANNON, SNIPER, MG, SLOW, TESLA
    };

private:
    sf::Vector2f m_pos;
    sf::Vector2f m_vel;
    float        m_damage;
    float        m_speed;
    float        m_radius;
    sf::Color    m_color;
    Kind         m_kind;
    bool         m_alive;
    // For SLOW projectiles
    float        m_slowFactor;
    float        m_slowDuration;
    // For TESLA — chain range
    float        m_chainRange;

    // Target enemy pointer (weak, do not delete)
    void* m_targetPtr;

public:
    Projectile(sf::Vector2f from, sf::Vector2f target, float damage, float speed, sf::Color col, Kind kind, void* targetPtr = nullptr, float slowFactor = 0.5f, float slowDuration = 2.f, float chainRange = 80.f) : m_pos(from), m_damage(damage), m_speed(speed), m_color(col), m_kind(kind), m_alive(true), m_slowFactor(slowFactor), m_slowDuration(slowDuration), m_chainRange(chainRange), m_targetPtr(targetPtr)
    {
        sf::Vector2f dir = target - from;
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len < 0.001f)
        {
            len = 1.f;
        }
        m_vel = (dir / len) * speed;

        // Radius by type
        switch (kind)
        {
        case Kind::CANNON:
            m_radius = 7.f;
            break;
        case Kind::SNIPER:
            m_radius = 4.f;
            break;
        case Kind::MG:
            m_radius = 3.f;
            break;
        case Kind::SLOW:
            m_radius = 6.f;
            break;
        case Kind::TESLA:
            m_radius = 5.f;
            break;
        }
    }

    void update(float dt)
    {
        if (!m_alive)
        {
            return;
        }
        m_pos += m_vel * dt;
        // Cull if off-screen
        if (m_pos.x < -50 || m_pos.x > 1400 || m_pos.y < -50 || m_pos.y > 900)
        {
            m_alive = false;
        }
    }

    void render(sf::RenderWindow& win) const
    {
        if (!m_alive) return;
        if (m_kind == Kind::TESLA)
        {
            sf::CircleShape s(m_radius);
            s.setOrigin(m_radius, m_radius);
            s.setFillColor(sf::Color(0, 220, 255, 220));
            s.setOutlineColor(sf::Color(180, 240, 255));
            s.setOutlineThickness(2.f);
            s.setPosition(m_pos);
            win.draw(s);
        }
        else if (m_kind == Kind::SLOW)
        {
            sf::CircleShape s(m_radius, 6);
            s.setOrigin(m_radius, m_radius);
            s.setFillColor(sf::Color(80, 80, 255, 200));
            s.setOutlineColor(sf::Color(160, 160, 255));
            s.setOutlineThickness(1.5f);
            s.setPosition(m_pos);
            win.draw(s);
        }
        else if (m_kind == Kind::CANNON)
        {
            sf::CircleShape s(m_radius);
            s.setOrigin(m_radius, m_radius);
            s.setFillColor(m_color);
            s.setOutlineColor(sf::Color(40, 40, 40));
            s.setOutlineThickness(2.f);
            s.setPosition(m_pos);
            win.draw(s);
        }
        else
        {
            sf::CircleShape s(m_radius);
            s.setOrigin(m_radius, m_radius);
            s.setFillColor(m_color);
            s.setPosition(m_pos);
            win.draw(s);
        }
    }

    // Getters
    sf::Vector2f get_Pos() const
    {
        return m_pos;
    }
    float  getDamage() const
    {
        return m_damage;
    }
    float  getRadius() const
    {
        return m_radius;
    }
    Kind   get_Kind()   const
    {
        return m_kind;
    }
    bool  is_Alive()  const
    {
        return m_alive;
    }
    void* getTargetPtr() const
    {
        return m_targetPtr;
    }
    float        getSlowFactor() const
    {
        return m_slowFactor;
    }
    float        getSlowDuration() const
    {
        return m_slowDuration;
    }
    float        getChainRange()  const
    {
        return m_chainRange;
    }

    void kill()
    {
        m_alive = false;
    }
};

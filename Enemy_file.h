#pragma once
#include "Constants_file.h"
#include "Map_file.h"
#include "Dynamic_Array_file.h"
#include "Sprite_Manager_file.h"
#include "Assest_file.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

//  Entity — abstract base
class Entity
{
protected:
    sf::Vector2f m_pos;
    bool  m_alive;
public:
    Entity(sf::Vector2f pos) : m_pos(pos), m_alive(true) {}
    virtual ~Entity() = default;
    virtual void  update(float dance) = 0;
    virtual void  render(sf::RenderWindow& win) const = 0;
    //getter / setter.
    virtual std::string getType() const = 0;
    sf::Vector2f getPos()  const
    {
        return m_pos;
    }
    bool Still_Alive() const
    {
        return m_alive;
    }
    void kill()
    {
        m_alive = false;
    }
    bool operator<(const Entity& o) const
    {
        return m_pos.x < o.m_pos.x;
    }
};

//  Enemy — abstract intermediate
class Enemy : public Entity
{
protected:
    float  m_hp, m_maxHp, m_speed, m_base_Speed;
    int    m_reward, m_way_point_Index;
    bool   m_reached_End;
    float  m_slowTimer;
    const Dynamic_Array<sf::Vector2f>* m_way_points;

    // Sprite
    SpriteRenderer m_sprite;
    bool           m_movingLeft;

    // Fallback shape color (if sprite not loaded)
    sf::Color m_bodyColor, m_outlineColor;
    float     m_radius;

public:
    Enemy(sf::Vector2f pos, float hp, float speed, int reward, const Dynamic_Array<sf::Vector2f>* wps, sf::Color body, sf::Color outline, float radius) : Entity(pos), m_hp(hp), m_maxHp(hp), m_speed(speed), m_base_Speed(speed), m_reward(reward), m_way_point_Index(1), m_reached_End(false), m_slowTimer(0.f), m_way_points(wps), m_movingLeft(false), m_bodyColor(body), m_outlineColor(outline), m_radius(radius)
    {
    }
    virtual ~Enemy() = default;

    virtual void  move(float dance) = 0;
    virtual void  Damage_Taken(float damage)
    {
        m_hp -= damage;
        if (m_hp <= 0)
        {
            m_alive = false;
        }
    }
    virtual std::string getType() const override = 0;

    void update(float dance) override
    {
        if (!m_alive || m_reached_End)
        {
            return;
        }
        if (m_slowTimer > 0.f)
        {
            m_slowTimer -= dance;
            if (m_slowTimer <= 0.f)
            {
                m_speed = m_base_Speed;
            }
        }
        m_sprite.update(dance);
        move(dance);
    }

    void render(sf::RenderWindow& win) const override
    {
        if (!m_alive)
        {
            return;
        }

        bool sprLoaded = Asset_Manager::get().texLoaded(spriteTexId());
        if (sprLoaded)
        {
            m_sprite.draw(win, m_pos, 255.f, m_movingLeft);
        }
        else
        {
            // Fallback: colored circle
            sf::CircleShape body(m_radius);
            body.setOrigin(m_radius, m_radius);
            body.setFillColor(m_bodyColor);
            body.setOutlineColor(m_outlineColor);
            body.setOutlineThickness(2.f);
            body.setPosition(m_pos);
            win.draw(body);
        }

        draw_Hp_Bar(win);
        draw_Extras(win);
    }

    virtual Asset_Manager::Tex spriteTexId() const = 0;
    virtual void draw_Extras(sf::RenderWindow& /*win*/) const {}

    void applySlow(float factor, float duration)
    {
        m_speed = m_base_Speed * factor;
        m_slowTimer = duration;
    }
    // getter / settter.
    float  getHp()  const
    {
        return m_hp;
    }
    float  getMaxHp() const
    {
        return m_maxHp;
    }
    float  getSpeed() const
    {
        return m_speed;
    }
    int    getReward()  const
    {
        return m_reward;
    }
    bool   reachedEnd() const
    {
        return m_reached_End;
    }
    int    waypointIdx() const
    {
        return m_way_point_Index;
    }
    void   setHp(float h)
    {
        m_hp = h;
    }

protected:
    void follow_Path(float dance)
    {
        if (!m_way_points || m_way_point_Index >= m_way_points->size())
        {
            m_reached_End = true; m_alive = false; return;
        }
        sf::Vector2f target = (*m_way_points)[m_way_point_Index];
        sf::Vector2f direction = target - m_pos;
        float d = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (d < 2.f)
        {
            if (++m_way_point_Index >= m_way_points->size())
            {
                m_reached_End = true; m_alive = false;
            }
        }
        else
        {
            sf::Vector2f norm = direction / d;
            m_movingLeft = (norm.x < 0);
            m_pos += norm * m_speed * dance;
        }
    }

    void draw_Hp_Bar(sf::RenderWindow& win) const
    {
        float barW = m_radius * 2.8f;
        float barH = 5.f;
        float bx = m_pos.x - barW * 0.5f;
        float by = m_pos.y - m_radius - 12.f;

        sf::RectangleShape bg(sf::Vector2f(barW, barH));
        bg.setFillColor(sf::Color(60, 0, 0));
        bg.setOutlineColor(sf::Color(20, 0, 0));
        bg.setOutlineThickness(1.f);
        bg.setPosition(bx, by);
        win.draw(bg);

        float ratio = (m_maxHp > 0) ? std::max(0.f, m_hp / m_maxHp) : 0.f;
        if (ratio > 0.f)
        {
            sf::RectangleShape fill(sf::Vector2f(barW * ratio, barH));
            sf::Color hpCol = (ratio > 0.6f) ? sf::Color(0, 200, 50) : (ratio > 0.3f) ? sf::Color(200, 180, 0) : sf::Color(220, 30, 30);
            fill.setFillColor(hpCol);
            fill.setPosition(bx, by);
            win.draw(fill);
        }
    }
};

//  Goblin — Basic_Enemy
class Basic_Enemy : public Enemy
{
public:                                                                                                             // speed and hp factor.
    Basic_Enemy(const Dynamic_Array<sf::Vector2f>* wps, float hp_Multiple = 1.f, float speed_Multiple = 1.f) : Enemy((*wps)[0], 50.f * hp_Multiple, 70.f * speed_Multiple, Cfg::GOLD_BASIC, wps, sf::Color(60, 160, 60), sf::Color(20, 80, 20), 12.f)
    {
        m_sprite.init(Asset_Manager::Tex::GOBLIN, 0.75f, 10.f);
    }
    void move(float distance) override
    {
        follow_Path(distance);
    }
    std::string getType() const override
    {
        return "Basic_Enemy";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::GOBLIN;
    }
};

//  Orc — Fast Enemy
class Fast_Enemy : public Enemy
{
public:
    Fast_Enemy(const Dynamic_Array<sf::Vector2f>* wps, float hp_Multiple = 1.f, float speed_Multiple = 1.f) : Enemy((*wps)[0], 25.f * hp_Multiple, 120.f * speed_Multiple, Cfg::GOLD_FAST, wps, sf::Color(100, 120, 160), sf::Color(40, 60, 100), 9.f)
    {
        m_sprite.init(Asset_Manager::Tex::ORC, 0.72f, 14.f);
    }
    void move(float distance) override
    {
        follow_Path(distance);
    }
    std::string getType() const override
    {
        return "Fast_Enemy";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::ORC;
    }

    void draw_Extras(sf::RenderWindow& win) const override
    {
        if (Asset_Manager::get().texLoaded(Asset_Manager::Tex::ORC))
        {
            return;
        }
        // Fallback speed trail
        for (int i = 1; i <= 3; ++i)
        {
            sf::CircleShape t(m_radius * (1.f - i * 0.2f));
            t.setOrigin(t.getRadius(), t.getRadius());
            t.setFillColor(sf::Color(100, 120, 160, static_cast<sf::Uint8>(70 - i * 20)));
            t.setPosition(m_pos.x - i * 6.f, m_pos.y);
            win.draw(t);
        }
    }
};

//  Troll — Tank Enemy
class Tank_Enemy : public Enemy
{
private:
    float m_healTimer;

public:
    Tank_Enemy(const Dynamic_Array<sf::Vector2f>* wps, float hp_Multiple = 1.f, float speed_Multiple = 1.f) : Enemy((*wps)[0], 500.f * hp_Multiple, 30.f * speed_Multiple, Cfg::GOLD_TANK, wps, sf::Color(120, 80, 40), sf::Color(60, 40, 20), 18.f), m_healTimer(0.f)
    {
        m_sprite.init(Asset_Manager::Tex::TROLL, 0.90f, 6.f);
    }
    void move(float dance) override
    {
        follow_Path(dance);
    }
    float getHealTimer() const
    {
        return m_healTimer;
    }
    void  resetHealTimer()
    {
        m_healTimer = 0.f;
    }

    std::string getType() const override
    {
        return "Tank_Enemy";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::TROLL;
    }
};

//  Dark Knight — Flying Enemy (flies straight to exit)
class Flying_Enemy : public Enemy
{
private:
    sf::Vector2f m_target;
    float  m_wing_Anime;
    bool  m_shieldActive;
    float  m_shieldCooldown;

public:
    Flying_Enemy(const Dynamic_Array<sf::Vector2f>* wps, float hp_Multiple = 1.f, float speed_Multiple = 1.f) : Enemy((*wps)[0], 60.f * hp_Multiple, 90.f * speed_Multiple, Cfg::GOLD_FLYING, wps, sf::Color(80, 60, 100), sf::Color(40, 20, 60), 11.f), m_target(wps->back()), m_wing_Anime(0.f), m_shieldActive(true), m_shieldCooldown(0.f)

    {
        m_sprite.init(Asset_Manager::Tex::DARKKNIGHT, 0.80f, 8.f);
    }
    void move(float distance) override
    {
        m_wing_Anime += distance * 6.f;
        m_sprite.update(distance);
        // Shield recharge
        if (!m_shieldActive && m_shieldCooldown > 0.f ) 
        {
            m_shieldCooldown -= distance;
            if (m_shieldCooldown <= 0.f)
            {
                m_shieldActive = true;
            }
        }

        sf::Vector2f direction = m_target - m_pos;
        float d = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (d < 4.f)
        {
            m_reached_End = true;
            m_alive = false; return;
        }
        sf::Vector2f norm = direction / d;
        m_movingLeft = (norm.x < 0);
        m_pos += norm * m_speed * distance;
    }
    void Damage_Taken(float damage) override
    {
        if (m_shieldActive)
        {
            m_shieldActive = false;
            m_shieldCooldown = 6.f;  // 6s to recharge
            return;                  // absorbs one hit
        }
        Enemy::Damage_Taken(damage);
    }

    std::string getType() const override
    {
        return "Flying_Enemy";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::DARKKNIGHT;
    }

    void draw_Extras(sf::RenderWindow& win) const override
    {
        // Floating glow under dark knight
        sf::CircleShape glow(10.f);
        glow.setOrigin(10.f, 10.f);
        glow.setFillColor(sf::Color(80, 0, 120,
            static_cast<sf::Uint8>(std::abs(std::sin(m_wing_Anime)) * 80 + 40)));
        glow.setPosition(m_pos.x, m_pos.y + 14.f);
        win.draw(glow);
        // Shield ring
        if (m_shieldActive)
        {
            sf::CircleShape shield(m_radius + 5.f + std::sin(m_wing_Anime) * 2.f);
            shield.setOrigin(shield.getRadius(), shield.getRadius());
            shield.setFillColor(sf::Color::Transparent);
            shield.setOutlineColor(sf::Color(100, 180, 255, 180));
            shield.setOutlineThickness(3.f);
            shield.setPosition(m_pos);
            win.draw(shield);
        }

    }
};

//  Dragon — Boss_Enemy  (regen + split on half HP)
class Boss_Enemy : public Enemy
{
private:
    float m_regen_Timer;
    bool  m_hasSplit;
    float m_anime_Timer;
public:
    bool wantsSplit;

    Boss_Enemy(const Dynamic_Array<sf::Vector2f>* wps, float hp_Multiple = 1.f, float speed_Multiple = 1.f) : Enemy((*wps)[0], 900.f * hp_Multiple, 25.f * speed_Multiple, Cfg::GOLD_BOSS, wps, sf::Color(200, 40, 20), sf::Color(140, 10, 0), 22.f), m_regen_Timer(0.f), m_hasSplit(false), m_anime_Timer(0.f), wantsSplit(false)
    {
        m_sprite.init(Asset_Manager::Tex::DRAGON, 1.05f, 7.f);
    }

    void move(float dance) override
    {
        m_anime_Timer += dance;
        m_regen_Timer += dance;
        if (m_regen_Timer >= 1.f)
        {
            m_regen_Timer = 0.f;
            m_hp += 3.f;
            if (m_hp > m_maxHp)
            {
                m_hp = m_maxHp;
            }
        }
        follow_Path(dance);
    }
    void Damage_Taken(float damage) override
    {
        m_hp -= damage;
        if (!m_hasSplit && m_hp <= m_maxHp * 0.5f)
        {
            m_hasSplit = true;
            wantsSplit = true;
        }
        if (m_hp <= 0)
        {
            m_alive = false;
        }
    }
    std::string getType() const override
    {
        return "Boss_Enemy";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::DRAGON;
    }

    void draw_Extras(sf::RenderWindow& win) const override
    {
        // Fire aura beneath dragon
        float pulse = std::sin(m_anime_Timer * 4.f) * 4.f;
        sf::CircleShape aura(m_radius + 8.f + pulse);
        aura.setOrigin(aura.getRadius(), aura.getRadius());
        aura.setFillColor(sf::Color::Transparent);
        aura.setOutlineColor(sf::Color(255, 80, 0, static_cast<sf::Uint8>(100 + std::sin(m_anime_Timer * 5.f) * 50)));
        aura.setOutlineThickness(3.f);
        aura.setPosition(m_pos);
        win.draw(aura);

        // Crown indicator (boss marker)
        if (!Asset_Manager::get().texLoaded(Asset_Manager::Tex::DRAGON))
        {
            sf::ConvexShape crown; crown.setPointCount(7);
            float cx = m_pos.x, cy = m_pos.y - m_radius - 6.f;
            crown.setPoint(0, sf::Vector2f(cx - 10.f, cy + 8.f));
            crown.setPoint(1, sf::Vector2f(cx - 10.f, cy));
            crown.setPoint(2, sf::Vector2f(cx - 4.f, cy + 5.f));
            crown.setPoint(3, sf::Vector2f(cx, cy - 3.f));
            crown.setPoint(4, sf::Vector2f(cx + 4.f, cy + 5.f));
            crown.setPoint(5, sf::Vector2f(cx + 10.f, cy));
            crown.setPoint(6, sf::Vector2f(cx + 10.f, cy + 8.f));
            crown.setFillColor(sf::Color(255, 215, 0));
            win.draw(crown);
        }
    }
};

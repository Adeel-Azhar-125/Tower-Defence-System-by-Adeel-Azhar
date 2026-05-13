#pragma once
#include "Constants_file.h"
#include "Enemy_file.h"
#include "Projectile_file.h"
#include "Dynamic_Array_file.h"
#include "Sprite_Manager_file.h"
#include "Assest_file.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

//  Tower — abstract base
class Tower : public Entity
{
protected:
    float  m_range, m_fireRate, m_fireCooldown, m_damage;
    int    m_cost, m_level, m_upgradeCost;
    std::string m_name;
    sf::Color   m_bodyColor, m_accentColor;
    float   m_baseRadius;
    SpriteRenderer m_sprite;
    float  m_idleAnim;

public:
    Tower(sf::Vector2f pos, float range, float fireRate, float damage, int cost, int upgradeCost, std::string name, sf::Color body, sf::Color accent, float baseRadius) : Entity(pos), m_range(range), m_fireRate(fireRate), m_fireCooldown(0.f), m_damage(damage), m_cost(cost), m_level(1), m_upgradeCost(upgradeCost), m_name(name), m_bodyColor(body), m_accentColor(accent), m_baseRadius(baseRadius), m_idleAnim(0.f)
    {
    }
    virtual ~Tower() = default;

    virtual void attack(Dynamic_Array<Enemy*>&, Dynamic_Array<Projectile>&, float) = 0;
    virtual std::string getType() const override = 0;
    virtual Asset_Manager::Tex spriteTexId() const = 0;
    virtual Asset_Manager::Sound fireSoundId() const = 0;

    void update(float dt) override
    {
        if (m_fireCooldown > 0.f)
        {
            m_fireCooldown -= dt;
        }
        m_idleAnim += dt;
        m_sprite.update(dt);
    }

    void render(sf::RenderWindow& win) const override
    {
        // Stone base platform
        sf::CircleShape base(m_baseRadius + 5.f);
        base.setOrigin(base.getRadius(), base.getRadius());
        base.setFillColor(sf::Color(40, 35, 50));
        base.setOutlineColor(sf::Color(80, 70, 60));
        base.setOutlineThickness(2.f);
        base.setPosition(m_pos);
        win.draw(base);

        bool sprLoaded = Asset_Manager::get().texLoaded(spriteTexId());
        if (sprLoaded)
        {
            // Gentle idle bob
            float bob = std::sin(m_idleAnim * 1.5f) * 1.5f;
            m_sprite.draw(win, sf::Vector2f(m_pos.x, m_pos.y + bob));
        }
        else
        {
            // Fallback shape
            sf::CircleShape body(m_baseRadius);
            body.setOrigin(m_baseRadius, m_baseRadius);
            body.setFillColor(m_bodyColor);
            body.setOutlineColor(m_accentColor);
            body.setOutlineThickness(2.f);
            body.setPosition(m_pos);
            win.draw(body);
            drawFallback(win);
        }

        // Level stars
        for (int i = 0; i < m_level; ++i)
        {
            sf::CircleShape star(3.5f, 5);
            star.setOrigin(3.5f, 3.5f);
            star.setFillColor(sf::Color(255, 215, 0));
            star.setOutlineColor(sf::Color(180, 140, 0));
            star.setOutlineThickness(1.f);
            star.setPosition(m_pos.x - 5.f + i * 7.f, m_pos.y + m_baseRadius + 5.f);
            win.draw(star);
        }
    }

    void drawRange(sf::RenderWindow& win) const
    {
        sf::CircleShape ring(m_range);
        ring.setOrigin(m_range, m_range);
        ring.setFillColor(Cfg::COL_RANGE());
        ring.setOutlineColor(Cfg::COL_RANGE_BD());
        ring.setOutlineThickness(1.5f);
        ring.setPosition(m_pos);
        win.draw(ring);
    }

    bool upgrade(int& gold)
    {
        if (m_level >= 3)
        {
            return false;
        }
        if (gold < m_upgradeCost)
        {
            return false;
        }
        gold -= m_upgradeCost;
        ++m_level;
        m_upgradeCost = static_cast<int>(m_upgradeCost * 1.5f);
        applyUpgrade();
        return true;
    }
    virtual void applyUpgrade()
    {
        m_damage *= 1.35f;
        m_range *= 1.1f;
        m_fireRate *= 1.15f;
    }
    // getter setter
    int getSellValue() const
    {
        return static_cast<int>(m_cost * 0.6f);
    }

    float getRange()  const
    {
        return m_range;
    }
    float getDamage()  const
    {
        return m_damage;
    }
    float  getFireRate() const
    {
        return m_fireRate;
    }
    int getCost()  const
    {
        return m_cost;
    }
    int  getLevel() const
    {
        return m_level;
    }
    int   getUpgradeCost() const
    {
        return m_upgradeCost;
    }
    std::string getName()  const
    {
        return m_name;
    }

protected:
    virtual void drawFallback(sf::RenderWindow&) const {}

    Enemy* findTarget(Dynamic_Array<Enemy*>& enemies, bool preferFar = true) const
    {
        Enemy* best = nullptr; int bestWP = -1;
        for (int i = 0; i < enemies.size(); ++i)
        {
            Enemy* e = enemies[i];
            if (!e || !e->Still_Alive()) continue;
            float dx = e->getPos().x - m_pos.x, dy = e->getPos().y - m_pos.y;
            if (std::sqrt(dx * dx + dy * dy) > m_range)
            {
                continue;
            }
            if (preferFar)
            {
                if (e->waypointIdx() > bestWP)
                {
                    bestWP = e->waypointIdx(); best = e;
                }
            }
            else
            {
                if (!best)
                {
                    best = e;
                }
            }
        }
        return best;
    }
    bool canFire()     const
    {
        return m_fireCooldown <= 0.f;
    }
    void resetCooldown()
    {
        m_fireCooldown = 1.f / m_fireRate;
    }
};

//  Archer — CannonTower
class CannonTower : public Tower
{
public:
    CannonTower(sf::Vector2f pos) : Tower(pos, 130.f, 0.8f, 80.f, Cfg::COST_CANNON, 60, Cfg::TOWER_NAMES[0], sf::Color(60, 120, 50), sf::Color(30, 80, 30), 15.f)
    {
        m_sprite.init(Asset_Manager::Tex::ARCHER, 0.82f, 3.f, true);
    }

    void attack(Dynamic_Array<Enemy*>& enemies, Dynamic_Array<Projectile>& proj, float dt) override
    {
        update(dt);
        if (!canFire()) return;
        Enemy* t = findTarget(enemies);
        if (!t)
        {
            return;
        }
        proj.push_back(Projectile(m_pos, t->getPos(), m_damage, 280.f, sf::Color(100, 200, 60), Projectile::Kind::CANNON, t));
        Asset_Manager::get().playSound(Asset_Manager::Sound::CANNON, 70.f);
        resetCooldown();
    }
    std::string getType()  const override
    {
        return "CannonTower";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::ARCHER;
    }
    Asset_Manager::Sound fireSoundId() const override
    {
        return Asset_Manager::Sound::CANNON;
    }
protected:
    void drawFallback(sf::RenderWindow& win) const override
    {
        sf::RectangleShape b(sf::Vector2f(22.f, 6.f));
        b.setOrigin(0.f, 3.f); b.setPosition(m_pos);
        b.setFillColor(sf::Color(40, 80, 20)); win.draw(b);
    }
};

//  Mage — SniperTower
class SniperTower : public Tower
{
public:
    SniperTower(sf::Vector2f pos) : Tower(pos, 240.f, 0.5f, 120.f, Cfg::COST_SNIPER, 80, Cfg::TOWER_NAMES[1], sf::Color(80, 40, 120), sf::Color(140, 80, 200), 13.f)
    {
        m_sprite.init(Asset_Manager::Tex::MAGE, 0.82f, 3.f, true);
    }

    void attack(Dynamic_Array<Enemy*>& enemies, Dynamic_Array<Projectile>& proj, float dt) override
    {
        update(dt);
        if (!canFire())
        {
            return;
        }
        Enemy* t = findTarget(enemies, true);
        if (!t)
        {
            return;
        }
        proj.push_back(Projectile(m_pos, t->getPos(), m_damage, 600.f, sf::Color(180, 100, 255), Projectile::Kind::SNIPER, t));
        Asset_Manager::get().playSound(Asset_Manager::Sound::SNIPER, 65.f);
        resetCooldown();
    }
    std::string getType()   const override
    {
        return "SniperTower";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::MAGE;
    }
    Asset_Manager::Sound fireSoundId() const override
    {
        return Asset_Manager::Sound::SNIPER;
    }
};

//  Paladin — MachineGunTower
class MachineGunTower : public Tower
{
public:
    MachineGunTower(sf::Vector2f pos) : Tower(pos, 110.f, 5.f, 15.f, Cfg::COST_MG, 50, Cfg::TOWER_NAMES[2], sf::Color(160, 140, 80), sf::Color(200, 180, 100), 14.f)
    {
        m_sprite.init(Asset_Manager::Tex::PALADIN, 0.82f, 3.f, true);
    }

    void attack(Dynamic_Array<Enemy*>& enemies, Dynamic_Array<Projectile>& proj, float dt) override
    {
        update(dt);
        if (!canFire())
        {
            return;
        }
        Enemy* t = findTarget(enemies);
        if (!t)
        {
            return;
        }
        proj.push_back(Projectile(m_pos, t->getPos(), m_damage, 450.f, sf::Color(255, 220, 80), Projectile::Kind::MG, t));
        Asset_Manager::get().playSound(Asset_Manager::Sound::MG, 55.f);
        resetCooldown();
    }
    std::string getType()    const override
    {
        return "MachineGunTower";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::PALADIN;
    }
    Asset_Manager::Sound fireSoundId() const override
    {
        return Asset_Manager::Sound::MG;
    }
};

//  Wizard — SlowTower
class SlowTower : public Tower
{
private:
    float m_pulseAnim;
public:
    SlowTower(sf::Vector2f pos) : Tower(pos, 120.f, 1.5f, 5.f, Cfg::COST_SLOW, 55, Cfg::TOWER_NAMES[3], sf::Color(40, 80, 160), sf::Color(80, 140, 240), 13.f), m_pulseAnim(0.f)
    {
        m_sprite.init(Asset_Manager::Tex::WIZARD, 0.82f, 3.f, true);
    }

    void attack(Dynamic_Array<Enemy*>& enemies, Dynamic_Array<Projectile>& proj, float dt) override
    {
        update(dt);
        m_pulseAnim += dt;
        if (!canFire())
        {
            return;
        }
        bool fired = false;
        for (int i = 0; i < enemies.size(); ++i)
        {
            Enemy* e = enemies[i];
            if (!e || !e->Still_Alive()) continue;
            float dx = e->getPos().x - m_pos.x, dy = e->getPos().y - m_pos.y;
            if (std::sqrt(dx * dx + dy * dy) <= m_range)
            {
                e->applySlow(0.45f, 2.f); fired = true;
            }
        }
        if (fired)
        {
            proj.push_back(Projectile(m_pos, sf::Vector2f(m_pos.x + m_range, m_pos.y), m_damage, 200.f, sf::Color(80, 120, 255), Projectile::Kind::SLOW));
            Asset_Manager::get().playSound(Asset_Manager::Sound::SLOW_SPELL, 60.f);
            resetCooldown();
        }
    }

    void render(sf::RenderWindow& win) const override
    {
        // Ice aura ring
        float r2 = m_range * (0.25f + 0.08f * std::sin(m_pulseAnim * 2.f));
        sf::CircleShape aura(r2);
        aura.setOrigin(r2, r2);
        aura.setFillColor(sf::Color(30, 60, 160, 25));
        aura.setOutlineColor(sf::Color(80, 140, 240, 50));
        aura.setOutlineThickness(1.f);
        aura.setPosition(m_pos);
        win.draw(aura);
        Tower::render(win);
    }
    std::string getType()   const override
    {
        return "Slow Tower";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::WIZARD;
    }
    Asset_Manager::Sound fireSoundId() const override
    {
        return Asset_Manager::Sound::SLOW_SPELL;
    }
};

//  Archmage — TeslaTower  (chain lightning)
class TeslaTower : public Tower
{
private:
    float m_chargeTimer, m_lightningTimer;
    Dynamic_Array<sf::Vector2f> m_lightningPts;
public:                                              //fire speed           
    TeslaTower(sf::Vector2f pos) : Tower(pos, 140.f, 0.6f, 60.f, Cfg::COST_TESLA, 90, Cfg::TOWER_NAMES[4], sf::Color(30, 10, 60), sf::Color(160, 60, 255), 15.f), m_chargeTimer(0.f), m_lightningTimer(0.f)
    {
        m_sprite.init(Asset_Manager::Tex::ARCHMAGE, 0.85f, 3.f, true);
    }

    void attack(Dynamic_Array<Enemy*>& enemies, Dynamic_Array<Projectile>& proj, float dt) override
    {
        update(dt);
        m_chargeTimer += dt; m_lightningTimer -= dt;
        if (!canFire())
        {
            return;
        }
        Enemy* first = findTarget(enemies);
        if (!first)
        {
            return;
        }

        m_lightningPts.clear();
        m_lightningPts.push_back(m_pos);
        Enemy* cur = first; int chains = 0;
        while (cur && chains < 4)
        {
            cur->Damage_Taken(m_damage);
            m_lightningPts.push_back(cur->getPos());
            ++chains;
            Enemy* next = nullptr; float best = 90.f;
            for (int i = 0; i < enemies.size(); ++i)
            {
                Enemy* e = enemies[i];
                if (!e || !e->Still_Alive() || e == cur || e == first) continue;
                float dx = e->getPos().x - cur->getPos().x;
                float dy = e->getPos().y - cur->getPos().y;
                float d = std::sqrt(dx * dx + dy * dy);
                if (d < best)
                {
                    best = d; next = e;
                }
            }

            cur = next;
        }
        m_lightningTimer = 0.18f; m_chargeTimer = 0.f;
        Asset_Manager::get().playSound(Asset_Manager::Sound::TESLA, 75.f);
        resetCooldown();
    }

    void render(sf::RenderWindow& win) const override
    {
        // Purple charge glow
        float glow = std::min(1.f, m_chargeTimer / (1.f / m_fireRate));
        sf::CircleShape g(m_baseRadius + 8.f);
        g.setOrigin(g.getRadius(), g.getRadius());
        g.setFillColor(sf::Color(100, 0, 200, static_cast<sf::Uint8>(glow * 90)));
        g.setPosition(m_pos);
        win.draw(g);

        Tower::render(win);

        if (m_lightningTimer > 0.f && m_lightningPts.size() > 1)
        {
            for (int i = 0; i < m_lightningPts.size() - 1; ++i)
            {
                // Double-draw for glow effect
                sf::Vertex thick[2] = { sf::Vertex(m_lightningPts[i],   sf::Color(200,100,255,180)),  sf::Vertex(m_lightningPts[i + 1], sf::Color(255,180,255,140)) };
                win.draw(thick, 2, sf::Lines);
                sf::Vertex thin[2] = { sf::Vertex(m_lightningPts[i],   sf::Color(255,255,255,220)),   sf::Vertex(m_lightningPts[i + 1], sf::Color(220,180,255,180)) };
                win.draw(thin, 2, sf::Lines);
            }
        }
    }
    std::string getType()  const override
    {
        return "TeslaTower";
    }
    Asset_Manager::Tex spriteTexId() const override
    {
        return Asset_Manager::Tex::ARCHMAGE;
    }
    Asset_Manager::Sound fireSoundId() const override
    {
        return Asset_Manager::Sound::TESLA;
    }
};

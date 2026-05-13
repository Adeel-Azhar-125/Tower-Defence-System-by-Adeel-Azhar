#pragma once
#include "Constants_file.h"
#include "Map_file.h"
#include "Enemy_file.h"
#include "Tower_file.h"
#include "Projectile_file.h"
#include "Wave_Manager_file.h"
#include "HUD_file.h"
#include "Dynamic_Array_file.h"
#include "Assest_file.h"
#include "System_Saving_file.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

//  Game_State — manages in-game state
//   1. Mouse coords now passed in as LOGICAL coords from
//   2. U / X keys work regardless of window size.
//   3. Sell/upgrade also wired to on-screen buttons in HUD.
//   4. Wave completion gold bonus now actually paid out.

class Game_State
{
private:
    Map  m_map;
    Dynamic_Array<Enemy*>  m_enemies;
    Dynamic_Array<Tower*>  m_towers;
    Dynamic_Array<Projectile>m_projectiles;
    WaveManager    m_Wave_Manager;
    HUD    m_hud;

    int m_gold;
    int  m_lives;
    int m_total_Gold_Earned;
    bool m_paused;
    bool  m_gameOver;
    bool  m_win;

    // Placement preview
    bool   m_placing_Tower;
    int  m_placing_Type;    // 0-4

    // Selected tower for info panel
    Tower* m_selected_Tower;
    int    m_selected_Tower_Idx;

    // Flash message
    std::string m_flash_Msg;
    float   m_flash_Timer;
    // Wave completion bonus tracking
    int    m_last_Bonus_Wave;

    // Particle effects
    struct Particle
    {
        sf::Vector2f pos = sf::Vector2f(0.f, 0.f);
        sf::Vector2f vel = sf::Vector2f(0.f, 0.f);
        float   life = 0.f;
        float  maxLife = 1.f;
        sf::Color color = sf::Color::White;
    };
    Dynamic_Array<Particle> m_particles;

public:
    Game_State(sf::Font& font) : m_Wave_Manager(&m_map.way_points), m_hud(font), m_gold(Cfg::START_GOLD), m_lives(Cfg::START_LIVES), m_total_Gold_Earned(Cfg::START_GOLD), m_paused(false), m_gameOver(false), m_win(false), m_placing_Tower(false), m_placing_Type(-1), m_selected_Tower(nullptr), m_selected_Tower_Idx(-1), m_flash_Timer(0.f), m_last_Bonus_Wave(0)
    {
    }

    ~Game_State()
    {
        clear_Entities();
    }
    //getter / setter.
    bool is_Game_Over() const
    {
        return m_gameOver;
    }
    bool isWin() const
    {
        return m_win;
    }
    int  getScore() const
    {
        return m_total_Gold_Earned;
    }
    int  getGold() const
    {
        return m_gold;
    }

    int  getWave() const
    {
        return m_Wave_Manager.getCurrentWave();
    }
    int  getLives() const
    {
        return m_lives;
    }


    //  Reset for new/restart game 
    void reset(sf::Font& font)
    {
        clear_Entities();
        m_gold = Cfg::START_GOLD;
        m_lives = Cfg::START_LIVES;
        m_total_Gold_Earned = Cfg::START_GOLD;
        m_paused = false;
        m_gameOver = false;
        m_win = false;
        m_placing_Tower = false;
        m_placing_Type = -1;
        m_selected_Tower = nullptr;
        m_selected_Tower_Idx = -1;
        m_flash_Timer = 0.f;
        m_last_Bonus_Wave = 0;
        m_hud.set_Selected_Tower(nullptr);
        m_hud.set_Selected_Button(-1);
        m_Wave_Manager = WaveManager(&m_map.way_points);
        System_Save::deleteSave();

    }

    //  Handle input events 
    void handleEvent(const sf::Event& ev, sf::Vector2f logicalMouse)
    {
        if (ev.type == sf::Event::KeyPressed)
        {
            switch (ev.key.code)
            {
            case sf::Keyboard::P:
                m_paused = !m_paused;
                flash(m_paused ? "Paused" : "Resumed");
                break;
            case sf::Keyboard::Escape:
                clear_Selection();
                break;
            case sf::Keyboard::N:
                start_Next_Wave();
                break;
            case sf::Keyboard::U:
                try_Upgrade_Selected();
                break;
            case sf::Keyboard::X:
                try_Sell_Selected();
                break;
            default:
                break;
            }
        }

        if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
        {
            handleLeftClick(logicalMouse);
        }
        if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Right)
        {
            clear_Selection();
        }

    }

    //  Update game logic 
    void update(float distance, sf::Vector2f )
    {
        if (m_paused || m_gameOver || m_win)
        {
            return;
        }

        m_Wave_Manager.update(distance, m_enemies);

        // Pay wave-completion bonus
        if (!m_Wave_Manager.isWaveActive())
        {
            int w = m_Wave_Manager.getCurrentWave();
            if (w > 0 && w > m_last_Bonus_Wave && m_enemies.empty())
            {
                int bonus = m_Wave_Manager.waveBonus();
                m_gold += bonus;
                m_total_Gold_Earned += bonus;
                m_last_Bonus_Wave = w;
                flash("Wave " + std::to_string(w) + " cleared! +" + std::to_string(bonus) + " gold bonus!");
                Asset_Manager::get().playSound(Asset_Manager::Sound::GOLD, 80.f);
            }
        }
        if (m_Wave_Manager.allWavesDone() && m_enemies.empty())
        {
            m_win = true;
            System_Save::saveHighScore(m_total_Gold_Earned, m_Wave_Manager.getCurrentWave());
            System_Save::deleteSave();
            Asset_Manager::get().playSound(Asset_Manager::Sound::VICTORY, 100.f);
            return;
        }

        update_Enemies(distance);

        for (int i = 0; i < m_towers.size(); ++i)
        {
            m_towers[i]->attack(m_enemies, m_projectiles, distance);
        }

        update_Projectiles(distance);
        update_Particles(distance);

        if (m_flash_Timer > 0.f)
        {
            m_flash_Timer -= distance;
        }

    }

    //  Render everything 
    void render(sf::RenderWindow& win, sf::Vector2f mousePos)
    {
        // Map
        m_map.draw(win);

        // Range preview while placing
        if (m_placing_Tower && m_placing_Type >= 0)
        {
            float range = towerRangeForType(m_placing_Type);
            sf::CircleShape rng(range);
            rng.setOrigin(range, range);
            rng.setFillColor(Cfg::COL_RANGE());
            rng.setOutlineColor(Cfg::COL_RANGE_BD());
            rng.setOutlineThickness(1.f);
            rng.setPosition(mousePos);
            win.draw(rng);

            // Ghost tower
            sf::CircleShape ghost(14.f);
            ghost.setOrigin(14.f, 14.f);
            sf::Color ghostCol = towerColorForType(m_placing_Type);
            ghostCol.a = 120;
            ghost.setFillColor(ghostCol);
            ghost.setPosition(mousePos);
            win.draw(ghost);
        }

        // Selected tower range
        if (m_selected_Tower)
        {
            m_selected_Tower->drawRange(win);
        }

        // Towers
        for (int i = 0; i < m_towers.size(); ++i)
        {
            m_towers[i]->render(win);
            // Highlight selected
            if (m_towers[i] == m_selected_Tower)
            {
                sf::CircleShape sel(16.f);
                sel.setOrigin(16.f, 16.f);
                sel.setFillColor(Cfg::COL_SEL());
                sel.setPosition(m_towers[i]->getPos());
                win.draw(sel);
            }
        }

        // Enemies
        for (int i = 0; i < m_enemies.size(); ++i)
        {
            m_enemies[i]->render(win);
        }

        // Projectiles
        for (int i = 0; i < m_projectiles.size(); ++i)
        {
            m_projectiles[i].render(win);
        }

        // Particles
        render_Particles(win);

        // HUD
        m_hud.set_Selected_Tower(m_selected_Tower);
        m_hud.draw(win, m_gold, m_lives, m_Wave_Manager.getCurrentWave(), m_Wave_Manager.getTotalWaves(), m_Wave_Manager.isWaveActive(), m_Wave_Manager.canStartWave(), m_paused);

        // Flash message
    }

    // Call with font for flash messages during render
    void renderFlash(sf::RenderWindow& win, sf::Font& font)
    {
        if (m_flash_Timer <= 0.f)
        {
            return;
        }
        sf::Text ft;
        ft.setFont(font);
        ft.setString(m_flash_Msg);
        ft.setCharacterSize(20);
        float alpha = std::min(1.f, m_flash_Timer / 0.5f) * 220.f;
        ft.setFillColor(sf::Color(255, 200, 80, static_cast<sf::Uint8>(alpha)));
        sf::FloatRect b = ft.getLocalBounds();
        ft.setPosition(Cfg::WIN_W_DEF / 2.f - b.width / 2.f, Cfg::WIN_H_DEF - Cfg::UI_HEIGHT - 40.f);
        win.draw(ft);
    }

    void start_Next_Wave()
    {
        if (m_Wave_Manager.startNextWave())
        {
            flash("Wave " + std::to_string(m_Wave_Manager.getCurrentWave()) + " incoming!");
            Asset_Manager::get().playSound(Asset_Manager::Sound::WAVE_START, 85.f);
        }
        else if (m_Wave_Manager.allWavesDone())
        {
            flash("All waves completed!");
        }
        else if (m_Wave_Manager.isWaveActive())
        {
            flash("Wave already in progress!");
        }
    }

    bool isPaused() const
    {
        return m_paused;
    }

private:
    //  Left click handler 
    void handleLeftClick(sf::Vector2f mouse)
    {
        // Check HUD clicks first
       // 1. Shop buttons (bottom panel)

        int btnId = m_hud.handleClick(mouse);
        if (btnId == 99) {
            // Next Wave button clicked
            start_Next_Wave();
            return;
        }

        if (btnId >= 0 && btnId < 5)
        {
            m_placing_Tower = true;
            m_placing_Type = btnId;
            m_selected_Tower = nullptr;
            m_selected_Tower_Idx = -1;
            m_hud.set_Selected_Tower(nullptr);
            flash("Click a grass tile to place " + std::string(Cfg::TOWER_NAMES[btnId]));

            return;
        }

        // 3. Upgrade / Sell buttons drawn by HUD
        if (m_selected_Tower)
        {
            sf::FloatRect upgradeRect = m_hud.getUpgradeButtonRect();
            sf::FloatRect sellRect = m_hud.getSellButtonRect();
            if (upgradeRect.contains(mouse))
            {
                try_Upgrade_Selected();
                return;
            }
            if (sellRect.contains(mouse))
            {
                try_Sell_Selected();
                return;
            }
        }

        // Click on game map
        if (mouse.y >= static_cast<float>(Cfg::WIN_H - Cfg::UI_HEIGHT))
        {
            return;
        }

        // If placing a tower
        if (m_placing_Tower)
        {
            try_to_Place_Tower(mouse);
            return;
        }

        // Click on existing tower to select
        for (int i = 0; i < m_towers.size(); ++i)
        {
            sf::Vector2f p = m_towers[i]->getPos();
            float dx = mouse.x - p.x, dy = mouse.y - p.y;
            if (std::sqrt(dx * dx + dy * dy) < 18.f)
            {
                m_selected_Tower = m_towers[i];
                m_selected_Tower_Idx = i;
                m_hud.set_Selected_Tower(m_selected_Tower);
                m_placing_Tower = false;
                m_placing_Type = -1;
                m_hud.set_Selected_Button(-1);

                return;
            }
        }

        // Deselect
        // 6. Click on empty map  deselect
        clear_Selection();
    }
    void clear_Selection()
    {
        m_placing_Tower = false;
        m_placing_Type = -1;
        m_selected_Tower = nullptr;
        m_selected_Tower_Idx = -1;
        m_hud.set_Selected_Tower(nullptr);
        m_hud.set_Selected_Button(-1);
    }
    void try_to_Place_Tower(sf::Vector2f mouse)
    {
        int col = static_cast<int>((mouse.x - Cfg::MAP_X) / Cfg::TILE);
        int row = static_cast<int>((mouse.y - Cfg::MAP_Y) / Cfg::TILE);

        if (!m_map.is_Placeable(col, row))
        {
            flash("Can only place towers on grass tiles!");
            return;
        }

        int cost = towerCostForType(m_placing_Type);
        if (m_gold < cost)
        {
            flash("Not enough gold!  Need: " + std::to_string(cost) + "   Have: " + std::to_string(m_gold));
            return;
        }

        sf::Vector2f pos = m_map.tileCenter(col, row);
        for (int i = 0; i < m_towers.size(); ++i)
        {
            float dx = m_towers[i]->getPos().x - pos.x;
            float dy = m_towers[i]->getPos().y - pos.y;
            if (std::sqrt(dx * dx + dy * dy) < Cfg::TILE * 0.5f)
            {
                flash("A tower already occupies that tile!");
                return;
            }
        }

        Tower* t = createTower(m_placing_Type, pos);
        if (!t)
        {
            return;
        }
        m_towers.push_back(t);
        m_gold -= cost;
        m_map.grid[row][col] = TileType::BLOCKED;

        Asset_Manager::get().playSound(Asset_Manager::Sound::PLACE_TOWER, 80.f);
        flash("Placed " + t->getName() + "!  Remaining gold: " +
            std::to_string(m_gold));
        // Keep placing mode active so multiple towers can be placed quickly
    }


    void render_Particles(sf::Vector2f mouse)
    {
        // Finding tile
        int col = static_cast<int>((mouse.x - Cfg::MAP_X) / Cfg::TILE);
        int row = static_cast<int>((mouse.y - Cfg::MAP_Y) / Cfg::TILE);

        if (!m_map.is_Placeable(col, row))
        {
            flash("Cannot place tower here!");
            return;
        }

        // Check cost
        int cost = towerCostForType(m_placing_Type);
        if (m_gold < cost)
        {
            flash("Not enough gold! (Need $" + std::to_string(cost) + ")");
            return;
        }

        // Check overlap with existing tower
        sf::Vector2f pos = m_map.tileCenter(col, row);
        for (int i = 0; i < m_towers.size(); ++i)
        {
            float dx = m_towers[i]->getPos().x - pos.x;
            float dy = m_towers[i]->getPos().y - pos.y;
            if (std::sqrt(dx * dx + dy * dy) < Cfg::TILE * 0.5f)
            {
                flash("Tower already here!");
                return;
            }
        }

        Tower* t = createTower(m_placing_Type, pos);
        if (!t)
        {
            return;
        }
        m_towers.push_back(t);
        m_gold -= cost;
        m_map.grid[row][col] = TileType::BLOCKED; // block tile

        flash("Placed " + t->getName() + "!");
        Asset_Manager::get().playSound(Asset_Manager::Sound::PLACE_TOWER, 80.f);
        // Keep placing mode (shift-click style — user presses ESC to exit)
    }

    Tower* createTower(int type, sf::Vector2f pos)
    {
        switch (type)
        {
        case 0:
            return new CannonTower(pos);
        case 1:
            return new SniperTower(pos);
        case 2:
            return new MachineGunTower(pos);
        case 3:
            return new SlowTower(pos);
        case 4:
            return new TeslaTower(pos);
        default:
            return nullptr;
        }
    }

    int towerCostForType(int t) const
    {
        const int costs[] = { Cfg::COST_CANNON, Cfg::COST_SNIPER,  Cfg::COST_MG, Cfg::COST_SLOW, Cfg::COST_TESLA };
        return (t >= 0 && t < 5) ? costs[t] : 9999;
    }

    float towerRangeForType(int t) const
    {
        const float ranges[] = { 130.f, 240.f, 110.f, 120.f, 140.f };
        return (t >= 0 && t < 5) ? ranges[t] : 100.f;
    }

    sf::Color towerColorForType(int t) const
    {
        const sf::Color cols[] = { sf::Color(200,140,60),sf::Color(80,200,80),  sf::Color(200,200,60), sf::Color(100,180,255),  sf::Color(0,220,255) };
        return (t >= 0 && t < 5) ? cols[t] : sf::Color::White;
    }

    void try_Upgrade_Selected()
    {
        if (!m_selected_Tower)
        {
            flash("Select a tower first!");
            return;
        }
        if (m_selected_Tower->upgrade(m_gold))
        {
            Asset_Manager::get().playSound(Asset_Manager::Sound::UPGRADE, 80.f);

            flash("Upgraded to Level " + std::to_string(m_selected_Tower->getLevel()) + "!");
            Asset_Manager::get().playSound(Asset_Manager::Sound::UPGRADE, 80.f);
        }
        else if (m_selected_Tower->getLevel() >= 3)
        {
            flash("Already max level!");
        }
        else
        {
            flash("Not enough gold to upgrade!" + std::to_string(m_selected_Tower->getUpgradeCost()));
        }
    }

    void try_Sell_Selected()
    {
        if (!m_selected_Tower || m_selected_Tower_Idx < 0)
        {
            flash("Select a tower first!");

            return;
        }
        int val = m_selected_Tower->getSellValue();
        m_gold += val;
        m_total_Gold_Earned += val;

        // Unblock tile
        int col = static_cast<int>((m_selected_Tower->getPos().x - Cfg::MAP_X) / Cfg::TILE);
        int row = static_cast<int>((m_selected_Tower->getPos().y - Cfg::MAP_Y) / Cfg::TILE);
        if (col >= 0 && col < Cfg::GRID_COLS && row >= 0 && row < Cfg::GRID_ROWS)
        {
            m_map.grid[row][col] = TileType::GRASS;
        }

        delete m_selected_Tower;
        m_towers.remove_at(m_selected_Tower_Idx);
        m_selected_Tower = nullptr;
        m_selected_Tower_Idx = -1;
        m_hud.set_Selected_Tower(nullptr);
        flash("Sold for $" + std::to_string(val) + "!");
    }

    void update_Enemies(float distance)
    {
        for (int i = m_enemies.size() - 1; i >= 0; --i)
        {
            Enemy* e = m_enemies[i];
            if (!e) continue;

            e->update(distance);

            if (e->Still_Alive() && e->getType() == "Tank_Enemy")
            {
                Tank_Enemy* troll = static_cast<Tank_Enemy*>(e);
                if (troll->getHealTimer() >= 2.f)
                {
                    troll->resetHealTimer();
                    for (int j = 0; j < m_enemies.size(); ++j)
                    {
                        if (!m_enemies[j] || !m_enemies[j]->Still_Alive() || j == i)
                        {
                            continue;
                        }
                        float dx = m_enemies[j]->getPos().x - e->getPos().x;
                        float dy = m_enemies[j]->getPos().y - e->getPos().y;
                        if (std::sqrt(dx * dx + dy * dy) < 80.f)
                        {
                            float newHp = m_enemies[j]->getHp() + 15.f;
                            if (newHp > m_enemies[j]->getMaxHp())
                            {
                                newHp = m_enemies[j]->getMaxHp();
                            }
                            m_enemies[j]->setHp(newHp);
                        }
                    }
                }
            }

            if (e->Still_Alive() && e->getType() == "Boss_Enemy")
            {
                Boss_Enemy* boss = static_cast<Boss_Enemy*>(e);
                if (boss->wantsSplit)
                {
                    boss->wantsSplit = false;
                    for (int s = 0; s < 2; ++s)
                        m_enemies.push_back(new Basic_Enemy(&m_map.way_points, 1.2f, 1.3f));
                    flash("The Dragon splits! Two goblins emerge!");
                }
            }

            if (!e->Still_Alive())
            {
                if (e->reachedEnd())
                {
                    --m_lives;
                    Asset_Manager::get().playSound(Asset_Manager::Sound::ESCAPED, 80.f);
                    flash("An enemy escaped! Lives: " + std::to_string(m_lives));
                    if (m_lives <= 0)
                    {
                        m_lives = 0;
                        m_gameOver = true;
                        System_Save::saveHighScore(m_total_Gold_Earned,
                            m_Wave_Manager.getCurrentWave());
                        System_Save::deleteSave();
                        Asset_Manager::get().playSound(Asset_Manager::Sound::GAME_OVER, 100.f);
                    }
                }
                else
                {
                    int reward = e->getReward();
                    m_gold += reward;
                    m_total_Gold_Earned += reward;
                    spawnDeathParticles(e->getPos(), e->getType());
                    if (e->getType() == "Boss_Enemy")
                        Asset_Manager::get().playSound(Asset_Manager::Sound::DRAGON_ROAR, 90.f);
                    else
                        Asset_Manager::get().playSound(Asset_Manager::Sound::ENEMY_DEATH, 70.f);
                    Asset_Manager::get().playSound(Asset_Manager::Sound::GOLD, 40.f);
                }
                delete e;
                m_enemies.remove_at(i);
            }
        }
    }

    void update_Projectiles(float distance)
    {
        for (int i = m_projectiles.size() - 1; i >= 0; --i)
        {
            Projectile& p = m_projectiles[i];
            p.update(distance);
            if (!p.is_Alive())
            {
                m_projectiles.remove_at(i);
                continue;
            }

            // Collision with enemies
            bool hit = false;
            for (int j = 0; j < m_enemies.size(); ++j)
            {
                Enemy* e = m_enemies[j];
                if (!e || !e->Still_Alive())
                {
                    continue;
                }
                float dx = e->getPos().x - p.get_Pos().x;
                float dy = e->getPos().y - p.get_Pos().y;
                float dist = std::sqrt(dx * dx + dy * dy);
                float hitR = p.getRadius() + 10.f;

                if (dist < hitR)
                {
                    if (p.get_Kind() == Projectile::Kind::SLOW)
                    {
                        e->applySlow(p.getSlowFactor(), p.getSlowDuration());
                    }
                    e->Damage_Taken(p.getDamage());
                    hit = true;
                    break;
                }
            }
            if (hit)
            {
                m_projectiles.remove_at(i);
            }
        }
        for (int i = m_enemies.size() - 1; i >= 0; --i)
        {
            Enemy* e = m_enemies[i];
            if (!e) continue;
            e->update(distance);
        }
    }
            //// Boss split
            //if (e->getType() == "Boss_Enemy")
            //{
            //    Boss_Enemy* boss = static_cast<Boss_Enemy*>(e);
            //    if (boss->wantsSplit) {
            //        boss->wantsSplit = false;
            //        for (int s = 0; s < 2; ++s)
            //            m_enemies.push_back(
            //                new Basic_Enemy(&m_map.way_points, 1.2f, 1.3f));
            //        flash("The Dragon splits! Two goblins emerge!");
            //    }
            //}

            //if (!e->Still_Alive())
            //{
            //    if (e->reachedEnd())
            //    {
            //        --m_lives;
            //        Asset_Manager::get().playSound(Asset_Manager::Sound::ESCAPED, 80.f);
            //        flash("An enemy escaped! Lives: " + std::to_string(m_lives));
            //        if (m_lives <= 0)
            //        {
            //            m_lives = 0;
            //            m_gameOver = true;
            //            System_Save::saveHighScore(m_total_Gold_Earned, m_Wave_Manager.getCurrentWave());
            //            System_Save::deleteSave();
            //            Asset_Manager::get().playSound(Asset_Manager::Sound::GAME_OVER, 100.f);
            //        }
            //    }
        //        else
        //        {
        //            int reward = e->getReward();
        //            m_gold += reward;
        //            m_total_Gold_Earned += reward;
        //            spawnDeathParticles(e->getPos(), e->getType());
        //            if (e->getType() == "Boss_Enemy")
        //            {
        //                Asset_Manager::get().playSound(Asset_Manager::Sound::DRAGON_ROAR, 90.f);
        //            }
        //            else
        //            {
        //                Asset_Manager::get().playSound(Asset_Manager::Sound::ENEMY_DEATH, 70.f);
        //            }
        //            Asset_Manager::get().playSound(Asset_Manager::Sound::GOLD, 40.f);
        //        }
        //        delete e;
        //        m_enemies.remove_at(i);
        //    }
        //}

    //}

    void update_Particles(float distance)
    {
        for (int i = m_particles.size() - 1; i >= 0; --i)
        {
            Particle& p = m_particles[i];
            p.life -= distance;
            p.pos += p.vel * distance;
            p.vel.y += 40.f * distance; // gravity
            if (p.life <= 0.f)
            {
                m_particles.remove_at(i);
            }
        }
    }

    void render_Particles(sf::RenderWindow& win) const
    {
        for (int i = 0; i < m_particles.size(); ++i)
        {
            const Particle& p = m_particles[i];
            float ratio = p.life / p.maxLife;
            float r = 4.f * ratio;
            if (r < 0.5f)
            {
                continue;
            }

            sf::CircleShape s(3.f * ratio);
            s.setOrigin(s.getRadius(), s.getRadius());
            s.setFillColor(sf::Color(p.color.r, p.color.g, p.color.b, static_cast<sf::Uint8>(ratio * 200.f)));
            s.setPosition(p.pos);
            win.draw(s);
        }
    }

    void spawnDeathParticles(sf::Vector2f pos, const std::string& type)
    {
        sf::Color col = sf::Color(255, 180, 60);
        if (type == "Fast_Enemy")
        {
            col = sf::Color(255, 100, 60);
        }
        if (type == "Tank_Enemy")
        {
            col = sf::Color(200, 150, 80);
        }
        if (type == "FlyingEnemy")
        {
            col = sf::Color(180, 80, 220);
        }
        if (type == "Boss_Enemy")
        {
            col = sf::Color(255, 50, 50);
        }

        for (int i = 0; i < 16; ++i)
        {
            float angle = static_cast<float>(i) * 3.14159f * 2.f / 16.f;
            float speed = 50.f + static_cast<float>(i % 4) * 25.f;
            Particle p;
            p.pos = pos;
            p.vel = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed - 40.f);
            p.life = 0.6f + static_cast<float>(i % 3) * 0.2f;
            p.maxLife = p.life;
            p.color = col;
            m_particles.push_back(p);
        }
    }

    void flash(const std::string& msg)
    {
        m_flash_Msg = msg;
        m_flash_Timer = 2.5f;
    }

    void clear_Entities()
    {
        for (int i = 0; i < m_enemies.size(); ++i)
        {
            delete m_enemies[i];
        }
        m_enemies.clear();
        for (int i = 0; i < m_towers.size(); ++i)
        {
            delete m_towers[i];
        }
        m_towers.clear();
        m_projectiles.clear();
        m_particles.clear();
    }
};

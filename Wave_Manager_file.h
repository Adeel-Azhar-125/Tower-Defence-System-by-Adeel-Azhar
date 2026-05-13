#pragma once
#include "Enemy_file.h"
#include "Dynamic_Array_file.h"
#include <SFML/Graphics.hpp>

//  EnemySpawnEntry — describes one enemy spawn event
struct SpawnEntry
{
    enum class Type { BASIC, FAST, TANK, FLYING, BOSS };
    Type  type = Type::BASIC;
    float delay = 0.f;
    float hp_Multiple = 1.f;
    float speed_Multiple = 1.f;
};

//  WaveManager — spawns 5 progressive waves
class WaveManager
{
private:
    int    m_currentWave;     // 0 = not started, 1-5 active
    int    m_totalWaves;
    float  m_spawnTimer;
    int    m_spawnIdx;
    bool   m_waveActive;
    bool   m_allWavesDone;

    // Spawn queue for current wave
    Dynamic_Array<SpawnEntry> m_spawnQueue;

    const Dynamic_Array<sf::Vector2f>* m_waypoints;

public:
    explicit WaveManager(const Dynamic_Array<sf::Vector2f>* wps) : m_currentWave(0), m_totalWaves(Cfg::TOTAL_WAVES), m_spawnTimer(0.f), m_spawnIdx(0), m_waveActive(false), m_allWavesDone(false), m_waypoints(wps)
    {
    }

    // Call to begin the next wave (called by player pressing Next Wave)
    bool startNextWave()
    {
        if (m_waveActive || m_allWavesDone)
        {
            return false;
        }
        ++m_currentWave;
        if (m_currentWave > m_totalWaves)
        {
            m_allWavesDone = true;
            return false;
        }
        buildWave(m_currentWave);
        m_spawnIdx = 0;
        m_spawnTimer = 0.f;
        m_waveActive = true;
        return true;
    }

    // Update: spawn enemies as time passes
    void update(float dt, Dynamic_Array<Enemy*>& enemies)
    {
        if (!m_waveActive || m_allWavesDone)
        {
            return;
        }

        m_spawnTimer += dt;

        while (m_spawnIdx < m_spawnQueue.size())
        {
            const SpawnEntry& se = m_spawnQueue[m_spawnIdx];
            if (m_spawnTimer < se.delay)
            {
                break;
            }
            spawnEnemy(se, enemies);
            ++m_spawnIdx;
        }

        // Wave ends when all spawned and all dead/escaped
        if (m_spawnIdx >= m_spawnQueue.size())
        {
            bool anyAlive = false;
            for (int i = 0; i < enemies.size(); ++i)
                if (enemies[i] && enemies[i]->Still_Alive())
                {
                    anyAlive = true;
                    break;
                }
            if (!anyAlive)
            {
                m_waveActive = false;
                if (m_currentWave >= m_totalWaves)
                {
                    m_allWavesDone = true;
                }
            }
        }
    }

    // Getters
    int  getCurrentWave()  const
    {
        return m_currentWave;
    }
    int  getTotalWaves()   const
    {
        return m_totalWaves;
    }
    bool isWaveActive()    const
    {
        return m_waveActive;
    }
    bool allWavesDone()    const
    {
        return m_allWavesDone;
    }
    bool canStartWave()    const
    {
        return !m_waveActive && !m_allWavesDone && m_currentWave < m_totalWaves;
    }

    // Gold bonus for completing wave
    int waveBonus() const
    {
        return 30 + m_currentWave * 15;
    }

private:
    void buildWave(int wave)
    {
        m_spawnQueue.clear();
        float t = 0.f;

        auto addGroup = [&](SpawnEntry::Type type, int count, float interval, float hpM, float spM)
            {
                for (int i = 0; i < count; ++i)
                {
                    SpawnEntry e;
                    e.type = type;
                    e.delay = t;
                    e.hp_Multiple = hpM;
                    e.speed_Multiple = spM;
                    m_spawnQueue.push_back(e);
                    t += interval;
                }
                t += 0.5f;
            };

        switch (wave)
        {
            // Wave 1 — Tutorial wave: only with  basics of functions.
        case 1:
            addGroup(SpawnEntry::Type::BASIC, 8, 1.2f, 1.0f, 1.0f);
            addGroup(SpawnEntry::Type::FAST, 3, 0.9f, 1.0f, 1.0f);
            break;

            // Wave 2 — Tanks arrive, more fast
        case 2:
            addGroup(SpawnEntry::Type::BASIC, 6, 1.0f, 1.2f, 1.0f);
            addGroup(SpawnEntry::Type::FAST, 5, 0.7f, 1.2f, 1.1f);
            addGroup(SpawnEntry::Type::TANK, 2, 2.5f, 1.0f, 1.0f);
            break;

            // Wave 3 — Flying enemies debut, stronger everything
        case 3:
            addGroup(SpawnEntry::Type::BASIC, 5, 0.9f, 1.5f, 1.1f);
            addGroup(SpawnEntry::Type::FAST, 6, 0.6f, 1.4f, 1.2f);
            addGroup(SpawnEntry::Type::FLYING, 4, 1.0f, 1.2f, 1.0f);
            addGroup(SpawnEntry::Type::TANK, 3, 2.0f, 1.3f, 1.0f);
            break;

            // Wave 4 — Dense assault, first mini-boss
        case 4:
            addGroup(SpawnEntry::Type::BASIC, 8, 0.7f, 1.8f, 1.2f);
            addGroup(SpawnEntry::Type::FAST, 8, 0.5f, 1.6f, 1.3f);
            addGroup(SpawnEntry::Type::TANK, 4, 1.8f, 1.5f, 1.1f);
            addGroup(SpawnEntry::Type::FLYING, 5, 0.8f, 1.5f, 1.2f);
            addGroup(SpawnEntry::Type::BOSS, 1, 3.0f, 0.7f, 1.0f);
            break;

            // Wave 5 — FINAL WAVE: all types, full scale boss
            //          This is the big one — everything comes!
        case 5:
            addGroup(SpawnEntry::Type::BASIC, 10, 0.6f, 2.2f, 1.3f);
            addGroup(SpawnEntry::Type::FAST, 10, 0.4f, 2.0f, 1.5f);
            addGroup(SpawnEntry::Type::FLYING, 8, 0.7f, 1.8f, 1.4f);
            addGroup(SpawnEntry::Type::TANK, 6, 1.5f, 2.0f, 1.2f);
            addGroup(SpawnEntry::Type::BASIC, 6, 0.5f, 2.5f, 1.4f);
            addGroup(SpawnEntry::Type::FAST, 6, 0.4f, 2.2f, 1.6f);
            addGroup(SpawnEntry::Type::BOSS, 2, 4.0f, 1.0f, 1.1f);
            addGroup(SpawnEntry::Type::FAST, 10, 0.4f, 2.0f, 1.5f);

            break;
        case 6:
            addGroup(SpawnEntry::Type::BASIC, 10, 0.6f, 2.2f, 1.3f);
            addGroup(SpawnEntry::Type::FAST, 10, 0.4f, 2.0f, 1.5f);
            addGroup(SpawnEntry::Type::FLYING, 8, 0.7f, 1.8f, 1.4f);
            addGroup(SpawnEntry::Type::TANK, 6, 1.5f, 2.0f, 1.2f);
            addGroup(SpawnEntry::Type::BASIC, 6, 0.5f, 2.5f, 1.4f);
            addGroup(SpawnEntry::Type::FAST, 6, 0.4f, 2.2f, 1.6f);
            addGroup(SpawnEntry::Type::BOSS, 2, 4.0f, 1.0f, 1.1f);
            break;
            //          This is the most big one — everything comes!

        case 7:
            addGroup(SpawnEntry::Type::BASIC, 10, 0.6f, 2.2f, 1.3f);
            addGroup(SpawnEntry::Type::FAST, 10, 0.4f, 2.0f, 1.5f);
            addGroup(SpawnEntry::Type::FLYING, 8, 0.7f, 1.8f, 1.4f);
            addGroup(SpawnEntry::Type::TANK, 6, 1.5f, 2.0f, 1.2f);
            addGroup(SpawnEntry::Type::BASIC, 6, 0.5f, 2.5f, 1.4f);
            addGroup(SpawnEntry::Type::FAST, 6, 0.4f, 2.2f, 1.6f);
            addGroup(SpawnEntry::Type::BOSS, 2, 4.0f, 1.0f, 1.1f);
            addGroup(SpawnEntry::Type::FLYING, 8, 0.7f, 1.8f, 1.4f);
            addGroup(SpawnEntry::Type::TANK, 6, 1.5f, 2.0f, 1.2f);

            break;



        default: break;
        }
    }

    void spawnEnemy(const SpawnEntry& se, Dynamic_Array<Enemy*>& enemies)
    {
        Enemy* e = nullptr;
        switch (se.type)
        {
        case SpawnEntry::Type::BASIC:
            e = new Basic_Enemy(m_waypoints, se.hp_Multiple, se.speed_Multiple);
            break;
        case SpawnEntry::Type::FAST:
            e = new Fast_Enemy(m_waypoints, se.hp_Multiple, se.speed_Multiple);
            break;
        case SpawnEntry::Type::TANK:
            e = new Tank_Enemy(m_waypoints, se.hp_Multiple, se.speed_Multiple);
            break;
        case SpawnEntry::Type::FLYING:
            e = new Flying_Enemy(m_waypoints, se.hp_Multiple, se.speed_Multiple);
            break;
        case SpawnEntry::Type::BOSS:
            e = new Boss_Enemy(m_waypoints, se.hp_Multiple, se.speed_Multiple);
            break;
        }
        if (e)
        {
            enemies.push_back(e);
        }
    }
};

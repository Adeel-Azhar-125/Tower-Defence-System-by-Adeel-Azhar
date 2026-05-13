#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

//  Asset_Manager is a singleton file that owns all textures (images / sprites of the enemies and the towers) & sounds of firing etc.
class Asset_Manager
{
public:
    // Texture slots
    enum class Tex
    {
        // images of enemies
        GOBLIN, ORC, TROLL, DARKKNIGHT, DRAGON,
        //images of towers
        ARCHER, MAGE, PALADIN, WIZARD, ARCHMAGE,
        //user interface
        UI_PANEL,
        COUNT
    };

    // Sound slots
    enum class Sound
    {
        //sound of towers
        CANNON, SNIPER, MG, SLOW_SPELL, TESLA,
        // death sound.
        ENEMY_DEATH, DRAGON_ROAR,
        //other sounds.
        WAVE_START, GAME_OVER, VICTORY,
        GOLD, PLACE_TOWER, UPGRADE, ESCAPED,
        COUNT
    };

private:
    sf::Texture m_textures[static_cast<int>(Tex::COUNT)];
    bool m_texLoaded[static_cast<int>(Tex::COUNT)];

    sf::SoundBuffer m_buffers[static_cast<int>(Sound::COUNT)];
    sf::Sound m_sounds[static_cast<int>(Sound::COUNT)];
    bool m_SoundLoaded[static_cast<int>(Sound::COUNT)];

    bool m_soundEnabled;

    Asset_Manager() : m_soundEnabled(true)
    {
        for (int i = 0; i < static_cast<int>(Tex::COUNT); ++i)
        {
            m_texLoaded[i] = false;
        }
        for (int i = 0; i < static_cast<int>(Sound::COUNT); ++i)
        {
            m_SoundLoaded[i] = false;
        }
    }

public:
    static Asset_Manager& get()
    {
        static Asset_Manager instant;
        return instant;
    }

    // No copy
    Asset_Manager(const Asset_Manager&) = delete;
    Asset_Manager& operator=(const Asset_Manager&) = delete;

    void load_All()
    {
        // Textures
        load_Tex(Tex::GOBLIN, "assets/enemies/goblin.png");
        load_Tex(Tex::ORC, "assets/enemies/orc.png");
        load_Tex(Tex::TROLL, "assets/enemies/troll.png");
        load_Tex(Tex::DARKKNIGHT, "assets/enemies/darkknight.png");
        load_Tex(Tex::DRAGON, "assets/enemies/dragon.png");
        load_Tex(Tex::ARCHER, "assets/towers/archer.png");
        load_Tex(Tex::MAGE, "assets/towers/mage.png");
        load_Tex(Tex::PALADIN, "assets/towers/paladin.png");
        load_Tex(Tex::WIZARD, "assets/towers/wizard.png");
        load_Tex(Tex::ARCHMAGE, "assets/towers/archmage.png");
        load_Tex(Tex::UI_PANEL, "assets/ui/panel.png");

        // Sounds
        load_Sound(Sound::CANNON, "assets/sounds/cannon.wav");
        load_Sound(Sound::SNIPER, "assets/sounds/sniper.wav");
        load_Sound(Sound::MG, "assets/sounds/machinegun.wav");
        load_Sound(Sound::SLOW_SPELL, "assets/sounds/slow.wav");
        load_Sound(Sound::TESLA, "assets/sounds/tesla.wav");
        load_Sound(Sound::ENEMY_DEATH, "assets/sounds/enemy_death.wav");
        load_Sound(Sound::DRAGON_ROAR, "assets/sounds/dragon_roar.wav");
        load_Sound(Sound::WAVE_START, "assets/sounds/wave_start.wav");
        load_Sound(Sound::GAME_OVER, "assets/sounds/game_over.wav");
        load_Sound(Sound::VICTORY, "assets/sounds/victory.wav");
        load_Sound(Sound::GOLD, "assets/sounds/gold.wav");
        load_Sound(Sound::PLACE_TOWER, "assets/sounds/place_tower.wav");
        load_Sound(Sound::UPGRADE, "assets/sounds/upgrade.wav");
        load_Sound(Sound::ESCAPED, "assets/sounds/escaped.wav");
    }

    // Get texture (returns fallback white 64x64 if not loaded)
    sf::Texture& tex(Tex id)
    {
        return m_textures[static_cast<int>(id)];
    }

    bool texLoaded(Tex id) const
    {
        return m_texLoaded[static_cast<int>(id)];
    }

    void playSound(Sound id, float volume = 100.f)
    {
        if (!m_soundEnabled)
        {
            return;
        }
        int i = static_cast<int>(id);
        if (!m_SoundLoaded[i])
        {
            return;
        }
        // Stop and replay
        m_sounds[i].setVolume(volume);
        m_sounds[i].stop();
        m_sounds[i].play();
    }

    void set_Sound_Enabled(bool e)
    {
        m_soundEnabled = e;
    }
    bool is_Sound_Enabled()  const
    {
        return m_soundEnabled;
    }

private:
    void load_Tex(Tex id, const std::string& path)
    {
        int i = static_cast<int>(id);
        if (m_textures[i].loadFromFile(path))
        {
            m_textures[i].setSmooth(true);
            m_texLoaded[i] = true;
        }
        // If load fails, texture stays default (white)
    }

    void load_Sound(Sound id, const std::string& path)
    {
        int i = static_cast<int>(id);
        if (m_buffers[i].loadFromFile(path))
        {
            m_sounds[i].setBuffer(m_buffers[i]);
            m_SoundLoaded[i] = true;
        }
    }
};

#pragma once
#include "Assest_file.h"
#include "Constants_file.h"
#include <SFML/Graphics.hpp>

//  SpriteRenderer — wraps an animated sprite sheet
//  Sheet layout: SPRITE_FRAMES frames, each SPRITE_W x SPRITE_H
class SpriteRenderer
{
private:
    sf::Sprite   m_sprite;
    Asset_Manager::Tex m_texId;
    float  m_frameTimer;
    float   m_frameRate;   // frames per second
    int     m_curFrame;
    float  m_scale;
    bool   m_animate;

public:
    SpriteRenderer() : m_texId(Asset_Manager::Tex::GOBLIN), m_frameTimer(0.f), m_frameRate(8.f), m_curFrame(0), m_scale(1.f), m_animate(true)
    {
    }

    void init(Asset_Manager::Tex texId, float scale = 1.f, float fps = 8.f, bool animate = true)
    {
        m_texId = texId;
        m_scale = scale;
        m_frameRate = fps;
        m_animate = animate;

        if (Asset_Manager::get().texLoaded(texId))
        {
            m_sprite.setTexture(Asset_Manager::get().tex(texId));
            m_sprite.setTextureRect(sf::IntRect(0, 0, Cfg::SPRITE_W, Cfg::SPRITE_H));
            m_sprite.setOrigin(Cfg::SPRITE_W / 2.f, Cfg::SPRITE_H / 2.f);
            m_sprite.setScale(scale, scale);
        }
    }

    void update(float dt)
    {
        if (!m_animate)
        {
            return;
        }
        m_frameTimer += dt;
        if (m_frameTimer >= 1.f / m_frameRate)
        {
            m_frameTimer = 0.f;
            m_curFrame = (m_curFrame + 1) % Cfg::SPRITE_FRAMES;
            if (Asset_Manager::get().texLoaded(m_texId))
            {
                m_sprite.setTextureRect(sf::IntRect(m_curFrame * Cfg::SPRITE_W, 0, Cfg::SPRITE_W, Cfg::SPRITE_H));
            }
        }
    }

    void draw(sf::RenderWindow& win, sf::Vector2f pos, float alpha = 255.f, bool flipX = false) const
    {
        if (!Asset_Manager::get().texLoaded(m_texId))
        {
            return;
        }

        sf::Sprite s = m_sprite;
        s.setPosition(pos);
        s.setColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(alpha)));
        if (flipX)
        {
            s.setScale(-m_scale, m_scale);
            s.setOrigin(Cfg::SPRITE_W / 2.f, Cfg::SPRITE_H / 2.f);
        }
        win.draw(s);
    }

    // Tower sprites use a fixed frame (no walk animation needed at idle)
    void setFrame(int f)
    {
        m_curFrame = f % Cfg::SPRITE_FRAMES;
        if (Asset_Manager::get().texLoaded(m_texId))
        {
            m_sprite.setTextureRect(sf::IntRect(m_curFrame * Cfg::SPRITE_W, 0, Cfg::SPRITE_W, Cfg::SPRITE_H));
        }
    }
};

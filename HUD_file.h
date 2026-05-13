#pragma once
#include "Constants_file.h"
#include "Tower_file.h"
#include "Dynamic_Array_file.h"
#include "System_Saving_file.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>

//  Tower_Button — clickable shop button in bottom UI panel
struct Tower_Button
{
    sf::RectangleShape rect;
    std::string  label;
    std::string   description;
    int cost;
    sf::Color  color;
    int towerTypeId; // 0-4
};

//  HUD — renders all in-game UI elements
class HUD
{
private:
    sf::Font& m_font;
    int  m_panelY;      // top of bottom panel

    Dynamic_Array<Tower_Button> m_buttons;

    // Selection info
    Tower* m_selected_Tower;
    int m_selected_Btn_Idx;
    sf::FloatRect m_upgradeRect;
    sf::FloatRect m_sellRect;
    sf::FloatRect m_nextWaveRect;

    // High score
    Save_Data m_save_Data;
    float    m_score_Refresh_Timer;

public:
    HUD(sf::Font& font) : m_font(font), m_panelY(static_cast<float>(Cfg::WIN_H - Cfg::UI_HEIGHT)), m_selected_Tower(nullptr), m_selected_Btn_Idx(-1), m_score_Refresh_Timer(0.f)
    {
        buildButtons();
        m_save_Data = System_Save::loadHighScore();

    }
    ///   getter / setter
    void set_Selected_Tower(Tower* t)
    {
        m_selected_Tower = t;
    }
    void set_Selected_Button(int id)
    {
        m_selected_Btn_Idx = id;
    }

    Tower* get_Selected_Tower() const
    {
        return m_selected_Tower;
    }
    int    get_Selected_Button() const
    {
        return m_selected_Btn_Idx;
    }
    sf::FloatRect getUpgradeButtonRect() const
    {
        return m_upgradeRect;
    }
    sf::FloatRect getSellButtonRect() const
    {
        return m_sellRect;
    }
    sf::FloatRect getNextWaveRect() const
    {
        return m_nextWaveRect;
    }


    // Returns tower type id if a shop button was clicked, else gives -1 otherwise
    int handleClick(sf::Vector2f mouse)
    {
        for (int i = 0; i < m_buttons.size(); ++i)
        {
            if (m_buttons[i].rect.getGlobalBounds().contains(mouse))
            {
                m_selected_Btn_Idx = i;
                m_selected_Tower = nullptr;
                return i;
            }
        }
        return -1;
    }
    void update(float distance)
    {
        m_score_Refresh_Timer += distance;
        if (m_score_Refresh_Timer > 10.f)
        {
            m_save_Data = System_Save::loadHighScore();
            m_score_Refresh_Timer = 0.f;
        }
    }

    void draw(sf::RenderWindow& win, int gold, int lives, int wave, int totalWaves, bool waveActive, bool canStartWave, bool paused) const
    {
        // Panel background
        sf::RectangleShape panel(sf::Vector2f(static_cast<float>(Cfg::WIN_W), static_cast<float>(Cfg::UI_HEIGHT)));
        panel.setPosition(0.f, m_panelY);
        panel.setFillColor(Cfg::COL_UI_BG());
        win.draw(panel);

        sf::RectangleShape border(sf::Vector2f(static_cast<float>(Cfg::WIN_W), 3.f));
        border.setPosition(0.f, m_panelY);
        border.setFillColor(sf::Color(160, 120, 30));
        win.draw(border);

        // Separator line
        sf::RectangleShape sep(sf::Vector2f(Cfg::WIN_W_DEF, 2.f));
        sep.setPosition(0.f, m_panelY);
        sep.setFillColor(sf::Color(60, 60, 80));
        win.draw(sep);

        // Stats: Gold / Lives / Wave
        float sx = 12.f;
        draw_Label(win, "GOLD", sx, m_panelY + 6, sf::Color(180, 140, 30));
        draw_Value(win, std::to_string(gold), sx, m_panelY + 26, Cfg::COL_GOLD(), 20);

        draw_Label(win, "LIVES", sx, m_panelY + 54, sf::Color(180, 50, 50));
        draw_Value(win, std::to_string(lives), sx, m_panelY + 74, Cfg::COL_LIVE(), 20);

        draw_Label(win, "WAVE", sx + 100.f, m_panelY + 6, sf::Color(60, 160, 180));
        draw_Value(win, std::to_string(wave) + "/" + std::to_string(totalWaves), sx + 100.f, m_panelY + 26, Cfg::COL_WAVE(), 20);

        // High score
        draw_Label(win, "BEST", sx + 100.f, m_panelY + 54, sf::Color(120, 100, 160));
        draw_Value(win, std::to_string(m_save_Data.highScore), sx + 100.f, m_panelY + 74, sf::Color(180, 160, 220), 16);

        if (paused)
        {
            sf::Text pt;
            pt.setFont(m_font);
            pt.setString("P A U S E D");
            pt.setCharacterSize(16);
            pt.setFillColor(sf::Color(255, 200, 60, 200));
            pt.setPosition(sx, m_panelY + 106.f);
            win.draw(pt);
        }
        for (int i = 0; i < m_buttons.size(); ++i)
        {
            const Tower_Button& btn = m_buttons[i];
            bool sel = (m_selected_Btn_Idx == i);

            sf::RectangleShape bg = btn.rect;
            bg.setFillColor(sel ? sf::Color(50, 45, 70) : sf::Color(28, 24, 40));
            bg.setOutlineColor(sel ? sf::Color(220, 180, 0) : btn.color);
            bg.setOutlineThickness(sel ? 2.5f : 1.5f);
            win.draw(bg);

            // Colour swatch
            sf::RectangleShape swatch(sf::Vector2f(8.f, 52.f));
            swatch.setFillColor(btn.color);
            swatch.setPosition(btn.rect.getPosition().x + 2.f, btn.rect.getPosition().y + 9.f);
            win.draw(swatch);

            // Name
            sf::Text nm;
            nm.setFont(m_font);
            nm.setString(btn.label);
            nm.setCharacterSize(12);
            nm.setFillColor(sel ? sf::Color(255, 230, 120) : sf::Color(210, 210, 210));
            nm.setPosition(btn.rect.getPosition().x + 14.f, btn.rect.getPosition().y + 6.f);
            win.draw(nm);

            // Description
            sf::Text desc;
            desc.setFont(m_font);
            desc.setString(btn.description);
            desc.setCharacterSize(9);
            desc.setFillColor(sf::Color(140, 140, 160));
            desc.setPosition(btn.rect.getPosition().x + 14.f, btn.rect.getPosition().y + 24.f);
            win.draw(desc);

            // Cost
            sf::Text cost;
            cost.setFont(m_font);
            cost.setString("$" + std::to_string(btn.cost));
            cost.setCharacterSize(13);
            cost.setFillColor(Cfg::COL_GOLD());
            cost.setPosition(btn.rect.getPosition().x + 14.f, btn.rect.getPosition().y + 52.f);
            win.draw(cost);
        }

        //  Right section: Selected tower info + buttons 
        const float IX = static_cast<float>(Cfg::WIN_W) - 270.f;
        const float IY = m_panelY + 6.f;

        if (m_selected_Tower)
        {
            draw_Tower_Info(win, IX, IY);
        }
        else {
            // Hint text
            sf::Text hint;
            hint.setFont(m_font);
            hint.setString("Click a tower\nto inspect it");
            hint.setCharacterSize(13);
            hint.setFillColor(sf::Color(80, 80, 100));
            hint.setPosition(IX, IY + 20.f);
            win.draw(hint);
        }

        //  Next Wave button 
        {
            // Position: right side, centred vertically in panel
            float nwX = static_cast<float>(Cfg::WIN_W) - 148.f;
            float nwY = m_panelY + 8.f;
            float nwW = 128.f;
            float nwH = 56.f;
            // Store rect for click detection (mutable via const_cast)
            const_cast<HUD*>(this)->m_nextWaveRect = sf::FloatRect(nwX, nwY, nwW, nwH);

            sf::RectangleShape nw(sf::Vector2f(nwW, nwH));
            nw.setPosition(nwX, nwY);
            if (canStartWave)
            {
                nw.setFillColor(sf::Color(15, 70, 15));
                nw.setOutlineColor(sf::Color(40, 200, 40));
            }
            else
            {
                nw.setFillColor(sf::Color(20, 20, 30));
                nw.setOutlineColor(sf::Color(50, 50, 60));
            }
            nw.setOutlineThickness(2.f);
            win.draw(nw);

            sf::Text nt;
            nt.setFont(m_font);
            if (canStartWave)
            {
                nt.setString("NEXT WAVE\n    [N]");
            }
            else if (!canStartWave && m_selected_Tower == nullptr)
            {
                nt.setString("Wave Active\n or Done");
            }
            else
            {
                nt.setString("NEXT WAVE\n    [N]");
            }
            nt.setCharacterSize(13);
            nt.setFillColor(canStartWave ? sf::Color(80, 230, 80) : sf::Color(60, 60, 80));
            nt.setPosition(nwX + 8.f, nwY + 8.f);
            win.draw(nt);
        }

        // Controls hint bar 
        sf::Text ctrl;
        ctrl.setFont(m_font);
        ctrl.setString("[ESC] Deselect   [P] Pause   [U] Upgrade   " "[X] Sell   [N] Wave   [F11] Fullscreen   [M] Mute");
        ctrl.setCharacterSize(10);
        ctrl.setFillColor(sf::Color(70, 70, 90));
        ctrl.setPosition(12.f, m_panelY + static_cast<float>(Cfg::UI_HEIGHT) - 16.f);
        win.draw(ctrl);

    }


private:
    void draw_Tower_Info(sf::RenderWindow& win, float ix, float iy) const
    {
        // Tower name + level badge
        sf::Text name;
        name.setFont(m_font);
        name.setString(m_selected_Tower->getName());
        name.setCharacterSize(15);
        name.setFillColor(sf::Color(180, 220, 255));
        name.setStyle(sf::Text::Bold);
        name.setPosition(ix, iy);
        win.draw(name);

        // Level stars
        for (int i = 0; i < m_selected_Tower->getLevel(); ++i)
        {
            sf::CircleShape star(5.f, 5);
            star.setOrigin(5.f, 5.f);
            star.setFillColor(sf::Color(255, 215, 0));
            star.setPosition(ix + 130.f + i * 14.f, iy + 8.f);
            win.draw(star);
        }

        // Stats
        draw_Static_Row(win, "Damage", fmtFloat(m_selected_Tower->getDamage()), ix, iy + 22);
        draw_Static_Row(win, "Range", fmtFloat(m_selected_Tower->getRange()), ix, iy + 38);
        draw_Static_Row(win, "Rate", fmtFloat(m_selected_Tower->getFireRate()) + "x", ix, iy + 54);

        //  Upgrade button 
        bool canUpgrade = (m_selected_Tower->getLevel() < 3);
        sf::RectangleShape upg(sf::Vector2f(120.f, 28.f));
        upg.setPosition(ix, iy + 74.f);
        upg.setFillColor(canUpgrade ? sf::Color(20, 60, 20) : sf::Color(30, 30, 40));
        upg.setOutlineColor(canUpgrade ? sf::Color(60, 180, 60) : sf::Color(60, 60, 80));
        upg.setOutlineThickness(1.5f);
        win.draw(upg);
        // Store rect for click detection
        const_cast<HUD*>(this)->m_upgradeRect = sf::FloatRect(ix, iy + 74.f, 120.f, 28.f);

        sf::Text ut;
        ut.setFont(m_font);
        if (canUpgrade)
        {
            ut.setString("[U] Upgrade $" + std::to_string(m_selected_Tower->getUpgradeCost()));
        }
        else
        {
            ut.setString("[U] MAX LEVEL");
        }
        ut.setCharacterSize(11);
        ut.setFillColor(canUpgrade ? sf::Color(80, 220, 80) : sf::Color(255, 215, 0));
        ut.setPosition(ix + 4.f, iy + 80.f);
        win.draw(ut);

        //  Sell button 
        sf::RectangleShape sell(sf::Vector2f(120.f, 28.f));
        sell.setPosition(ix, iy + 108.f);
        sell.setFillColor(sf::Color(60, 20, 20));
        sell.setOutlineColor(sf::Color(180, 60, 60));
        sell.setOutlineThickness(1.5f);
        win.draw(sell);
        const_cast<HUD*>(this)->m_sellRect = sf::FloatRect(ix, iy + 108.f, 120.f, 28.f);

        sf::Text st;
        st.setFont(m_font);
        st.setString("[X] Sell $" + std::to_string(m_selected_Tower->getSellValue()));
        st.setCharacterSize(11);
        st.setFillColor(sf::Color(220, 100, 100));
        st.setPosition(ix + 4.f, iy + 114.f);
        win.draw(st);
    }

    void draw_Static_Row(sf::RenderWindow& win, const std::string& label, const std::string& val, float x, float y) const
    {
        sf::Text L, V;
        L.setFont(m_font); L.setString(label + ":"); L.setCharacterSize(11);
        L.setFillColor(sf::Color(140, 140, 160)); L.setPosition(x, y);
        win.draw(L);
        V.setFont(m_font); V.setString(val); V.setCharacterSize(11);
        V.setFillColor(sf::Color(220, 220, 220)); V.setPosition(x + 55.f, y);
        win.draw(V);
    }
    void draw_Label(sf::RenderWindow& win, const std::string& s, float x, float y, sf::Color c) const
    {
        sf::Text t; t.setFont(m_font); t.setString(s);
        t.setCharacterSize(10); t.setFillColor(c);
        t.setPosition(x, y); win.draw(t);
    }
    void draw_Value(sf::RenderWindow& win, const std::string& s, float x, float y, sf::Color c, int sz) const
    {
        sf::Text t; t.setFont(m_font); t.setString(s);
        t.setCharacterSize(static_cast<unsigned>(sz));
        t.setFillColor(c); t.setPosition(x, y);
        win.draw(t);
    }

    void buildButtons()
    {
        struct B { const char* label; const char* desc; int cost; sf::Color col; };
        B info[5] = { {"Archer",   "High dmg\nSlow rate",  Cfg::COST_CANNON, sf::Color(140,180,80)}, {"Mage",     "Max range\nSingle tgt", Cfg::COST_SNIPER, sf::Color(160,80,220)},   {"Paladin",  "Rapid fire\nSwarm dmg", Cfg::COST_MG,     sf::Color(200,180,80)},    {"Wizard",   "AoE slow\nArea ctrl",   Cfg::COST_SLOW,   sf::Color(80,140,220)}, {"Archmage", "Chain bolt\n4 targets",  Cfg::COST_TESLA,  sf::Color(100,40,200)} };

        float startX = 210.f;
        float btnW = 90.f;
        float btnH = 70.f;
        float gap = 6.f;

        for (int i = 0; i < 5; ++i)
        {
            Tower_Button btn;
            btn.rect.setSize(sf::Vector2f(btnW, btnH));
            btn.rect.setPosition(startX + i * (btnW + gap), m_panelY + 8.f);
            btn.label = info[i].label;
            btn.description = info[i].desc;
            btn.cost = info[i].cost;
            btn.color = info[i].col;
            btn.towerTypeId = i;
            m_buttons.push_back(btn);
        }
    }


    static std::string fmtFloat(float v)
    {
        std::ostringstream ss;
        ss.precision(1);
        ss << std::fixed << v;
        return ss.str();
    }
};

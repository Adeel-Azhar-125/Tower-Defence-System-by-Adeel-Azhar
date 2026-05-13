#pragma once
#include <SFML/Graphics.hpp>
#include "System_Saving_file.h"
#include <cmath>
#include <string>

//  Screen_State — which screen is showing
enum class Screen_State
{
    LOADING, MAIN_MENU, HOW_TO_PLAY, PLAYING, PAUSED, GAME_OVER, WIN
};

//  Menu_Choice — result of main menu interaction
enum class Menu_Choice
{
    NONE, NEW_GAME, RESUME, RESTART, HOW_TO_PLAY, QUIT
};

//  Screen_Manager — handles all non-gameplay screens
class Screen_Manager
{
private:
    sf::Font& m_font;
    float  m_load_Progress;   // 0..1
    float  m_load_Timer;
    float  m_anime_Timer;

    // Menu items
    struct Menu_Item
    {
        std::string label;
        Menu_Choice  choice;
        sf::FloatRect bounds;
    };
    Menu_Item m_Menu_Items[6];
    int m_menu_Count;
    int  m_hovered_Item;
    bool m_hasGame;   // whether a game is in progress (for RESUME)

public:
    Screen_Manager(sf::Font& font) : m_font(font), m_load_Progress(0.f), m_load_Timer(0.f), m_anime_Timer(0.f), m_menu_Count(0), m_hovered_Item(-1), m_hasGame(false)
    {
        build_Menu();
    }

    void setHasGame(bool h)
    {
        m_hasGame = h;
        build_Menu();
    }

    // Returns true when loading is complete
    bool updateLoading(float dt)
    {
        m_load_Timer += dt;
        m_load_Progress = std::min(1.f, m_load_Timer / 3.0f);
        return m_load_Progress >= 1.f;
    }

    void updateAnim(float dt)
    {
        m_anime_Timer += dt;
    }

    //  Draw loading screen 
    void drawLoading(sf::RenderWindow& win) const
    {
        win.clear(sf::Color(10, 10, 20));

        // Background stars
        for (int i = 0; i < 80; ++i)
        {
            float px = static_cast<float>((i * 169 + 90) % Cfg::WIN_W_DEF);
            float py = static_cast<float>((i * 120 + 70) % (Cfg::WIN_H_DEF - 60));
            //speed of stars blinking during startup.
            float br = std::sin(m_anime_Timer * 3.5f + i) * 2.5f + 2.5f;
            sf::CircleShape star(1.2f);
            star.setPosition(px, py);
            star.setFillColor(sf::Color(200, 200, 255, static_cast<sf::Uint8>(br * 180)));
            win.draw(star);
        }

        // Title
        //main title handler.
        sf::Text title;
        title.setFont(m_font);
        title.setString("TOWER DEFENSE SYSTEM");
        title.setCharacterSize(95);
        title.setFillColor(sf::Color(100, 200, 255));
        title.setStyle(sf::Text::Bold);
        centre_Text(title, Cfg::WIN_W_DEF / 2.f, 200.f);
        win.draw(title);

        sf::Text sub;
        sub.setFont(m_font);
        sub.setString("By MUHAMMAD ADEEL AZHAR");
        sub.setCharacterSize(15);
        sub.setFillColor(sf::Color(160, 160, 200));
        centre_Text(sub, Cfg::WIN_W_DEF / 2.f, 335.f);
        win.draw(sub);

        // Progress bar
        //loading bar size handler.
        float barW = 800.f, barH = 20.f;
        float bx = (Cfg::WIN_W_DEF - barW) / 2.f, by = 500.f;

        sf::RectangleShape barBg(sf::Vector2f(barW, barH));
        barBg.setPosition(bx, by);
        barBg.setFillColor(sf::Color(30, 30, 50));
        barBg.setOutlineColor(sf::Color(60, 60, 100));
        barBg.setOutlineThickness(1.5f);
        win.draw(barBg);

        sf::RectangleShape barFill(sf::Vector2f(barW * m_load_Progress, barH));
        barFill.setPosition(bx, by);
        barFill.setFillColor(sf::Color(0, 180, 255));
        win.draw(barFill);

        sf::Text pct;
        pct.setFont(m_font);
        pct.setString("Loading... " + std::to_string(static_cast<int>(m_load_Progress * 100)) + "%");
        pct.setCharacterSize(16);
        pct.setFillColor(sf::Color(160, 160, 200));
        // loading position handler.
        centre_Text(pct, Cfg::WIN_W_DEF / 2.f, 530.f);
        win.draw(pct);

        // Loading tips
        const char* tips[] = { "Tip: Place towers on grass tiles, not on the path!", "Tip: Tesla Tower chains lightning to multiple enemies.", "Tip: Slow Tower cripples fast enemy rushes.", "Tip: Upgrade towers to dramatically boost their stats.", "Tip: Sell unwanted towers for 60% of their cost." };
        int tipIdx = static_cast<int>(m_anime_Timer * 2.4f) % 5;
        sf::Text tip;
        tip.setFont(m_font);
        tip.setString(tips[tipIdx]);
        tip.setCharacterSize(14);
        tip.setFillColor(sf::Color(120, 160, 120));
        // tips position handler.
        centre_Text(tip, Cfg::WIN_W_DEF / 2.f, 580.f);
        win.draw(tip);
    }

    //  Draw main menu 
    void drawMainMenu(sf::RenderWindow& win, sf::Vector2f mouse) const
    {
        win.clear(sf::Color(10, 12, 22));

        // Animated background
        for (int i = 0; i < 50; ++i)
        {
            float px = static_cast<float>((i * 211 + 70) % Cfg::WIN_W_DEF);
            float py = static_cast<float>((i * 131 + 50) % Cfg::WIN_H_DEF);
            float br = std::sin(m_anime_Timer + i * 0.4f) * 1.5f + 1.5f;
            sf::CircleShape s(1.5f);
            s.setPosition(px, py);
            s.setFillColor(sf::Color(100, 150, 255, static_cast<sf::Uint8>(br * 120)));
            win.draw(s);
        }

        // Decorative tower 
        drawDecoTower(win, 150.f, 300.f, sf::Color(30, 80, 130, 120));
        drawDecoTower(win, Cfg::WIN_W_DEF - 150.f, 300.f, sf::Color(30, 80, 130, 120));

        // Title
        sf::Text title;
        title.setFont(m_font);
        title.setString("TOWER DEFENSE SYSTEM");
        title.setCharacterSize(80);
        title.setFillColor(sf::Color(80, 180, 255));
        title.setStyle(sf::Text::Bold);
        centre_Text(title, Cfg::WIN_W_DEF / 2.f, 80.f);
        win.draw(title);

        // Glow effect on title
        sf::Text glow = title;
        glow.setFillColor(sf::Color(40, 100, 200, static_cast<sf::Uint8>(std::sin(m_anime_Timer * 2.f) * 40 + 40)));
        glow.setPosition(title.getPosition().x + 2.f, title.getPosition().y + 2.f);
        win.draw(glow);
        win.draw(title);

        sf::Text sub;
        sub.setFont(m_font);
        sub.setString("Five Waves of Fury — Will You Survive?");
        sub.setCharacterSize(25);
        sub.setFillColor(sf::Color(160, 160, 200));
        centre_Text(sub, Cfg::WIN_W_DEF / 2.f, 170.f);
        win.draw(sub);

        // Menu items
        for (int i = 0; i < m_menu_Count; ++i)
        {
            bool hovered = (i == m_hovered_Item) || m_Menu_Items[i].bounds.contains(mouse);
            draw_Menu_Item(win, m_Menu_Items[i], hovered);
        }

        // Footer
        sf::Text footer;
        footer.setFont(m_font);
        footer.setString("National University of Computing & Emerging Sciences — OOP Project");
        footer.setCharacterSize(11);
        footer.setFillColor(sf::Color(60, 60, 80));
        centre_Text(footer, Cfg::WIN_W_DEF / 2.f, Cfg::WIN_H_DEF - 22.f);
        win.draw(footer);
    }

    // Returns menu choice on click, NONE otherwise
    Menu_Choice handle_Menu_Click(sf::Vector2f mouse)
    {
        for (int i = 0; i < m_menu_Count; ++i)
        {
            if (m_Menu_Items[i].bounds.contains(mouse))
            {
                return m_Menu_Items[i].choice;
            }
        }
        return Menu_Choice::NONE;
    }

    void update_Menu_Hover(sf::Vector2f mouse)
    {
        m_hovered_Item = -1;
        for (int i = 0; i < m_menu_Count; ++i)
        {
            if (m_Menu_Items[i].bounds.contains(mouse))
            {
                m_hovered_Item = i;
                break;
            }
        }
    }

    //  How To Play screen 
    void draw_How_To_Play(sf::RenderWindow& win) const
    {
        win.clear(sf::Color(10, 12, 22));

        sf::Text title;
        title.setFont(m_font);
        title.setString("HOW TO PLAY");
        title.setCharacterSize(47);
        title.setFillColor(sf::Color(80, 180, 255));
        title.setStyle(sf::Text::Bold);
        centre_Text(title, Cfg::WIN_W_DEF / 2.f, 40.f);
        win.draw(title);

        const char* lines[] = {
            "OBJECTIVE: Survive all 5 waves of enemies. Earn gold by killing them.",
            "",
            "CONTROLS:",
            "  Left Click on grass  — Place selected tower",
            "  Left Click on tower  — Select / inspect that tower",
            "  U -> Upgrade selected tower",
            "  X                    - Sell selected tower (60% refund)",
            "  N                    -  Start next wave",
            "  P                    -  Pause / Resume",
            "  Right click          -  Deselect tower / Back to menu",
            "",
            "ENEMIES:",
            "  Archer      — Basic Enemy    (Average HP and speed)",
            "  Mad         — Fast Enemy     (Low HP, very fast)",
            "  Paladin     — Tank Enemy     (Huge HP, slow)",
            "  Wizard      — Flying Enemy   (Ignores path, Flies straight)",
            "  Archmage    — Boss Enemy     (Regenerates HP, Splits on half-HP)",
            "",
            "TOWERS (click in bottom panel to select, then click map to place):",
            "  Cannon  $100  — High damage, slow fire rate",
            "  Sniper  $120  — Very long range, single target",
            "  MG      $80   — Rapid fire, lower damage",
            "  Slow    $90   — Slows all nearby enemies",
            "  Tesla   $150  — Chains lightning to up to 4 enemies",
            "",
            "Press ESC or click to return to menu"
        };

        float y = 100.f;
        for (int i = 0; i < 26; ++i)
        {
            sf::Text line;
            line.setFont(m_font);
            line.setString(lines[i]);
            line.setCharacterSize(14);
            bool isHeader = (lines[i][0] != ' ' && lines[i][0] != '\0');
            line.setFillColor(isHeader ? sf::Color(180, 200, 255) : sf::Color(160, 160, 180));
            line.setPosition(80.f, y);
            win.draw(line);
            y += 20.f;
        }
    }

    //  Game Over screen 
    void draw_Game_Over(sf::RenderWindow& win, int wave, int score) const
    {
        win.clear(sf::Color(20, 5, 5));

        sf::Text title;
        title.setFont(m_font);
        title.setString("GAME OVER");
        title.setCharacterSize(80);
        title.setFillColor(sf::Color(220, 40, 40));
        title.setStyle(sf::Text::Bold);
        centre_Text(title, Cfg::WIN_W_DEF / 2.f, 140.f);
        float pulse = std::sin(m_anime_Timer * 3.f) * 10.f;
        title.setPosition(title.getPosition().x, 140.f + pulse);
        win.draw(title);

        sf::Text info;
        info.setFont(m_font);
        info.setString("You survived until Wave " + std::to_string(wave));
        info.setCharacterSize(24);
        info.setFillColor(sf::Color(200, 180, 180));
        centre_Text(info, Cfg::WIN_W_DEF / 2.f, 280.f);
        win.draw(info);

        sf::Text scoreText;
        scoreText.setFont(m_font);
        scoreText.setString("Gold Earned: " + std::to_string(score));
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(Cfg::COL_GOLD());
        centre_Text(scoreText, Cfg::WIN_W_DEF / 2.f, 320.f);
        win.draw(scoreText);

        drawPrompt(win, "Press R to Restart   |   ESC for Main Menu", 420.f);
    }

    //  Win screen 
    void drawWin(sf::RenderWindow& win, int score) const
    {
        win.clear(sf::Color(5, 20, 5));

        // Celebration particles (static seed)
        for (int i = 0; i < 60; ++i)
        {
            float px = static_cast<float>((i * 173) % Cfg::WIN_W_DEF);
            float py = static_cast<float>((i * 91 + static_cast<int>(m_anime_Timer * 50) * i) % Cfg::WIN_H_DEF);
            sf::Color confetti(static_cast<sf::Uint8>((i * 67) % 255), static_cast<sf::Uint8>((i * 113) % 255), static_cast<sf::Uint8>((i * 151) % 255), 200);
            sf::RectangleShape conf(sf::Vector2f(6.f, 6.f));
            conf.setPosition(px, py);
            conf.setFillColor(confetti);
            conf.setRotation(m_anime_Timer * 60.f + i * 15.f);
            win.draw(conf);
        }

        sf::Text title;
        title.setFont(m_font);
        title.setString("VICTORY!");
        title.setCharacterSize(90);
        title.setFillColor(sf::Color(60, 220, 80));
        title.setStyle(sf::Text::Bold);
        centre_Text(title, Cfg::WIN_W_DEF / 2.f, 130.f);
        win.draw(title);

        sf::Text sub;
        sub.setFont(m_font);
        sub.setString("You defended the base through all 5 waves!");
        sub.setCharacterSize(22);
        sub.setFillColor(sf::Color(180, 240, 180));
        centre_Text(sub, Cfg::WIN_W_DEF / 2.f, 270.f);
        win.draw(sub);

        sf::Text sc;
        sc.setFont(m_font);
        sc.setString("Total Gold Earned: " + std::to_string(score));
        sc.setCharacterSize(20);
        sc.setFillColor(Cfg::COL_GOLD());
        centre_Text(sc, Cfg::WIN_W_DEF / 2.f, 310.f);
        win.draw(sc);

        drawPrompt(win, "Press R to Play Again   |   ESC for Main Menu", 420.f);
    }

private:
    void build_Menu()
    {
        m_menu_Count = 0;
        float cx = Cfg::WIN_W_DEF / 2.f;
        float startY = 230.f;
        float step = 58.f;

        auto add = [&](const char* label, Menu_Choice ch)
            {
                float w = 280.f, h = 46.f;
                m_Menu_Items[m_menu_Count].label = label;
                m_Menu_Items[m_menu_Count].choice = ch;
                m_Menu_Items[m_menu_Count].bounds = sf::FloatRect(cx - w / 2.f, startY + m_menu_Count * step, w, h);
                ++m_menu_Count;
            };

        add("NEW GAME", Menu_Choice::NEW_GAME);
        if (m_hasGame)
        {
            add("RESUME", Menu_Choice::RESUME);
        }
        add("RESTART", Menu_Choice::RESTART);
        add("HOW TO PLAY", Menu_Choice::HOW_TO_PLAY);
        add("QUIT", Menu_Choice::QUIT);
    }

    void draw_Menu_Item(sf::RenderWindow& win, const Menu_Item& item, bool hovered) const
    {
        //blocks position handler.
        sf::RectangleShape bg(sf::Vector2f(item.bounds.width, item.bounds.height));
        bg.setPosition(item.bounds.left, item.bounds.top);
        bg.setFillColor(hovered ? sf::Color(40, 80, 120) : sf::Color(20, 30, 50));
        bg.setOutlineColor(hovered ? sf::Color(80, 180, 255) : sf::Color(40, 60, 100));
        bg.setOutlineThickness(2.f);
        win.draw(bg);

        sf::Text text;
        text.setFont(m_font);
        text.setString(item.label);
        text.setCharacterSize(30);
        text.setFillColor(hovered ? sf::Color(255, 255, 255) : sf::Color(160, 190, 220));
        if (hovered) text.setStyle(sf::Text::Bold);
        sf::FloatRect tb = text.getLocalBounds();
        text.setPosition(item.bounds.left + (item.bounds.width - tb.width) / 2.f - tb.left, item.bounds.top + (item.bounds.height - tb.height) / 2.f - tb.top);
        win.draw(text);
    }

    void centre_Text(sf::Text& t, float cx, float y) const
    {
        sf::FloatRect b = t.getLocalBounds();
        t.setPosition(cx - b.width / 2.f - b.left, y);
    }

    void drawPrompt(sf::RenderWindow& win, const std::string& msg, float y) const
    {
        float alpha = std::sin(m_anime_Timer * 2.f) * 80.f + 175.f;
        sf::Text prompt;
        prompt.setFont(m_font);
        prompt.setString(msg);
        prompt.setCharacterSize(18);
        prompt.setFillColor(sf::Color(200, 200, 220, static_cast<sf::Uint8>(alpha)));
        sf::FloatRect b = prompt.getLocalBounds();
        prompt.setPosition(Cfg::WIN_W_DEF / 2.f - b.width / 2.f - b.left, y);
        win.draw(prompt);
    }

    void drawDecoTower(sf::RenderWindow& win, float x, float y, sf::Color col) const
    {
        sf::RectangleShape base(sf::Vector2f(50.f, 80.f));
        base.setPosition(x - 25.f, y);
        base.setFillColor(col);
        win.draw(base);
        sf::CircleShape top(28.f, 3);
        top.setOrigin(28.f, 28.f);
        top.setPosition(x, y);
        top.setFillColor(sf::Color(col.r, col.g, col.b, col.a / 2));
        win.draw(top);
    }
};

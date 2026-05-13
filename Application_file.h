#pragma once
#include "Constants_file.h"
#include "Screen_Manager_file.h"
#include "Game_state_file.h"
#include "Assest_file.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

//  Application — top-level class owning window + state machine
//  in this we can do Window resize (maintains aspect ratio)
//  Asset loading with progress feedback(images of the game are loaded).
class Application
{
private:
    sf::RenderWindow  m_win;
    sf::Font          m_font;
    sf::Clock         m_clock;
    sf::View          m_view;         // logical 1280x720 view

    Screen_State       m_state;
    Screen_Manager* m_screens;
    Game_State* m_game;

    bool m_game_Exists;
    bool m_full_screen;

    // Window size tracking
    int m_winW, m_winH;

public:
    Application() : m_state(Screen_State::LOADING), m_screens(nullptr), m_game(nullptr), m_game_Exists(false), m_full_screen(false), m_winW(Cfg::WIN_W_DEF), m_winH(Cfg::WIN_H_DEF)
    {
        createWindow(false);
        loadFont();

        // Load all assets (textures + sounds)
        Asset_Manager::get().load_All();

        m_screens = new Screen_Manager(m_font);
    }

    ~Application()
    {
        delete m_game;
        delete m_screens;
    }

    void run()
    {
        while (m_win.isOpen())
        {
            float distance = m_clock.restart().asSeconds();
            if (distance > 0.1f)
            {
                distance = 0.1f;
            }

            process_Events();
            update(distance);
            render();
        }
    }

private:
    void createWindow(bool fullscreen)
    {
        m_full_screen = fullscreen;
        if (m_win.isOpen())
        {
            m_win.close();
        }

        if (fullscreen)
        {
            sf::VideoMode desk = sf::VideoMode::getDesktopMode();
            m_winW = static_cast<int>(desk.width);
            m_winH = static_cast<int>(desk.height);
            m_win.create(desk, Cfg::TITLE, sf::Style::Fullscreen);
        }
        else
        {
            m_winW = Cfg::WIN_W_DEF;
            m_winH = Cfg::WIN_H_DEF;
            m_win.create(sf::VideoMode(m_winW, m_winH), Cfg::TITLE,  sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize);
        }
        m_win.setFramerateLimit(Cfg::FPS);
        update_View();
    }

    void update_View()
    {
        // Always render into logical 1280x720 space, letterboxed if needed
        float winRatio = static_cast<float>(m_win.getSize().x) / static_cast<float>(m_win.getSize().y);
        float gameRatio = static_cast<float>(Cfg::WIN_W_DEF) / static_cast<float>(Cfg::WIN_H_DEF);

        float vx = 0.f, vy = 0.f, vw = 1.f, vh = 1.f;
        if (winRatio > gameRatio)
        {
            vw = gameRatio / winRatio;
            vx = (1.f - vw) / 2.f;
        }
        else
        {
            vh = winRatio / gameRatio;
            vy = (1.f - vh) / 2.f;
        }
        m_view = sf::View(sf::FloatRect(0.f, 0.f, static_cast<float>(Cfg::WIN_W_DEF), static_cast<float>(Cfg::WIN_H_DEF)));
        m_view.setViewport(sf::FloatRect(vx, vy, vw, vh));
        m_win.setView(m_view);
    }

    // Map window pixel coords - logical game coords
    sf::Vector2f map_Mouse()
    {
        sf::Vector2i mp = sf::Mouse::getPosition(m_win);
        return m_win.mapPixelToCoords(mp, m_view);
    }

    void loadFont()
    {
        const char* paths[] = { "C:/Windows/Fonts/Arial.ttf", nullptr };
        for (int i = 0; paths[i]; ++i)
        {
            if (m_font.loadFromFile(paths[i]))
            {
                break;
            }

            (void)0;
        }
    }

    void process_Events()
    {
        sf::Event ev;
        sf::Vector2f mouse = map_Mouse();

        while (m_win.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                m_win.close();
                return;
            }

            // Resize event — recalculate letterbox
            if (ev.type == sf::Event::Resized)
            {
                m_winW = static_cast<int>(ev.size.width);
                m_winH = static_cast<int>(ev.size.height);
                update_View();
            }

            // F11 = toggle full_screen
            if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::F11)
            {
                createWindow(!m_full_screen);
                mouse = map_Mouse();
                continue;  // skip rest of this event, process next
            }

            // M = mute toggle
            if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::M)
            {
                Asset_Manager::get().set_Sound_Enabled(!Asset_Manager::get().is_Sound_Enabled());
            }

            switch (m_state)
            {
            case Screen_State::LOADING:
                break;

            case Screen_State::MAIN_MENU:
                if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
                {
                    handle_Menu_Choice(m_screens->handle_Menu_Click(mouse));
                }
                if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape)
                {
                    m_win.close();
                }
                break;

            case Screen_State::HOW_TO_PLAY:
                if (ev.type == sf::Event::KeyPressed || ev.type == sf::Event::MouseButtonPressed)
                {
                    m_state = Screen_State::MAIN_MENU;
                }
                break;

            case Screen_State::PLAYING:
                if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape)
                {
                    m_state = Screen_State::MAIN_MENU;
                    m_screens->setHasGame(m_game_Exists);
                    break;
                }
                if (m_game)
                {
                    sf::Vector2f logMouse = mouse;
                    if (ev.type == sf::Event::MouseButtonPressed)
                    {
                        sf::Vector2i px(ev.mouseButton.x, ev.mouseButton.y);
                        logMouse = m_win.mapPixelToCoords(px, m_view);
                    }
                    m_game->handleEvent(ev, logMouse);
                }
                break;

            case Screen_State::GAME_OVER:
                if (ev.type == sf::Event::KeyPressed)
                {
                    if (ev.key.code == sf::Keyboard::R)
                    {
                        restart_Game();
                    }
                    if (ev.key.code == sf::Keyboard::Escape)
                    {
                        m_state = Screen_State::MAIN_MENU;
                    }
                } break;

            case Screen_State::WIN:
                if (ev.type == sf::Event::KeyPressed)
                {
                    if (ev.key.code == sf::Keyboard::R)
                    {
                        restart_Game();
                    }
                    if (ev.key.code == sf::Keyboard::Escape)
                    {
                        m_state = Screen_State::MAIN_MENU;
                    }
                } break;

            default: break;
            }
        }
    }

    void update(float distance)
    {
        sf::Vector2f mouse = map_Mouse();
        m_screens->updateAnim(distance);

        switch (m_state)
        {
        case Screen_State::LOADING:
            if (m_screens->updateLoading(distance))
            {
                m_state = Screen_State::MAIN_MENU;
            }
            break;
        case Screen_State::MAIN_MENU:
            m_screens->update_Menu_Hover(mouse);
            break;
        case Screen_State::PLAYING:
            if (m_game)
            {
                m_game->update(distance, mouse);
                if (m_game->is_Game_Over())
                {
                    m_state = Screen_State::GAME_OVER;
                }
                if (m_game->isWin())
                {
                    m_state = Screen_State::WIN;
                }
            }
            break;
        default: break;
        }
    }

    void render()
    {
        sf::Vector2f mouse = map_Mouse();

        // Letterbox fill
        m_win.clear(sf::Color(5, 3, 10));

        switch (m_state)
        {
        case Screen_State::LOADING:
            m_screens->drawLoading(m_win);
            break;
        case Screen_State::MAIN_MENU:
            m_screens->drawMainMenu(m_win, mouse);
            break;
        case Screen_State::HOW_TO_PLAY:
            m_screens->draw_How_To_Play(m_win);
            break;
        case Screen_State::PLAYING:
            if (m_game)
            {
                m_game->render(m_win, mouse);
                m_game->renderFlash(m_win, m_font);
            }
            break;
        case Screen_State::GAME_OVER:
            if (m_game)
                m_screens->draw_Game_Over(m_win, m_game->getWave(), m_game->getScore());
            break;
        case Screen_State::WIN:
            if (m_game)
            {
                m_screens->drawWin(m_win, m_game->getScore());
            }
            break;
        default: break;
        }

        // Sound 
        // fullscreen status overlay
        draw_Status_Overlay();

        m_win.display();
    }

    void draw_Status_Overlay()
    {
        sf::Text t;
        t.setFont(m_font);
        std::string txt = "[F11] ";
        txt += m_full_screen ? "Windowed" : "Full_screen";
        txt += "   [M] ";
        txt += Asset_Manager::get().is_Sound_Enabled() ? "Mute" : "Unmute";
        t.setString(txt);
        t.setCharacterSize(11);
        t.setFillColor(sf::Color(80, 80, 100, 160));
        sf::FloatRect b = t.getLocalBounds();
        t.setPosition(static_cast<float>(Cfg::WIN_W_DEF) - b.width - b.left - 8.f, 4.f);
        m_win.draw(t);
    }

    void handle_Menu_Choice(Menu_Choice ch)
    {
        switch (ch)
        {
        case Menu_Choice::NEW_GAME:
            start_New_Game();
            break;
        case Menu_Choice::RESUME:
            if (m_game_Exists && m_game)
            {
                m_state = Screen_State::PLAYING;
            }
            break;
        case Menu_Choice::RESTART:
            restart_Game();
            break;
        case Menu_Choice::HOW_TO_PLAY:
            m_state = Screen_State::HOW_TO_PLAY;
            break;
        case Menu_Choice::QUIT:
            m_win.close();
            break;
        default: break;
        }
    }

    void start_New_Game()
    {
        delete m_game;
        m_game = new Game_State(m_font);
        m_game_Exists = true;
        m_screens->setHasGame(true);
        m_state = Screen_State::PLAYING;
    }

    void restart_Game()
    {
        if (!m_game)
        {
            start_New_Game();
            return;
        }
        m_game->reset(m_font);
        m_game_Exists = true;
        m_state = Screen_State::PLAYING;
    }
};

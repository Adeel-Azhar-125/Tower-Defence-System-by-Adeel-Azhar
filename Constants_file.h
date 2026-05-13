#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace Cfg
{
    // Window will starts with pixels 1280x720.
    // it supports supports resize & fullscreen.

    constexpr int  WIN_W_DEF = 1280;
    constexpr int  WIN_H_DEF = 720;
    constexpr int  FPS = 60;
    constexpr int   WIN_W = WIN_W_DEF;
    constexpr int   WIN_H = WIN_H_DEF;

    const std::string TITLE = "Fantasy Tower Defense";

    // Grid
    constexpr int  TILE = 48;
    constexpr int  GRID_COLS = 26;
    constexpr int  GRID_ROWS = 13;          // scren tiles control.
    constexpr int  UI_HEIGHT = 144;

    constexpr int  MAP_X = 0;
    constexpr int  MAP_Y = 0;

    // Economy
    constexpr int  START_GOLD = 200;
    constexpr int  START_LIVES = 20;
    constexpr int  TOTAL_WAVES = 7;

    // Gold rewards
    constexpr int   GOLD_BASIC = 10;
    constexpr int   GOLD_FAST = 15;
    constexpr int   GOLD_TANK = 30;
    constexpr int   GOLD_FLYING = 20;
    constexpr int   GOLD_BOSS = 50;

    // Tower costs
    constexpr int   COST_CANNON = 100;
    constexpr int   COST_SNIPER = 120;
    constexpr int   COST_MG = 80;
    constexpr int   COST_SLOW = 90;
    constexpr int   COST_TESLA = 150;

    // Fantasy character names
    const std::string ENEMY_NAMES[5] = { "Goblin", "Orc Warrior", "Troll", "Dark Knight", "Dragon" };
    const std::string TOWER_NAMES[5] = { "Archer", "Mage", "Paladin", "Wizard", "Archmage" };

    // Sprite sheet: 4 frames , 64 pixel wide, 64 pixel tall
    constexpr int SPRITE_FRAMES = 4;
    constexpr int SPRITE_W = 64;
    constexpr int SPRITE_H = 64;

    // Colors 
    inline sf::Color COL_PATH()
    {
        return sf::Color(200, 60, 20);
    }
    inline sf::Color COL_GRASS()
    {
        return sf::Color(60, 30, 10);
    }
    inline sf::Color COL_UI_BG()
    {
        return sf::Color(20, 15, 30);
    }
    inline sf::Color COL_GOLD()
    {
        return sf::Color(255, 215, 0);
    }
    inline sf::Color COL_LIVE()
    {
        return sf::Color(220, 50, 50);
    }
    inline sf::Color COL_WAVE()
    {
        return sf::Color(80, 200, 255);
    }
    inline sf::Color COL_SEL()
    {
        return sf::Color(255, 255, 0, 120);
    }
    inline sf::Color COL_RANGE()
    {
        return sf::Color(255, 255, 255, 30);
    }
    inline sf::Color COL_RANGE_BD()
    {
        return sf::Color(255, 255, 255, 70);
    }
    inline sf::Color COL_DARK()
    {
        return sf::Color(10, 8, 18);
    }
}

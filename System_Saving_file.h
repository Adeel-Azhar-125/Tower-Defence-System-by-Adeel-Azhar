#pragma once
#include <fstream>
#include <string>

struct Save_Data
{
    int  highScore = 0;
    int  highWave = 0;
    bool hasGame = false;
    int  gold = 0;
    int  lives = 0;
    int  currentWave = 0;
};

class System_Save
{
private:
    static const std::string SAVE_FILE;
    static const std::string SCORE_FILE;

public:
    // Save high score
    static void saveHighScore(int score, int wave)
    {
        Save_Data cur = loadHighScore();
        if (score > cur.highScore || wave > cur.highWave)
        {
            std::ofstream f(SCORE_FILE, std::ios::binary);
            if (!f)
            {
                return;
            }
            int magic = 0x54445346; // "TDSF"
            f.write(reinterpret_cast<char*>(&magic), 4);
            f.write(reinterpret_cast<char*>(&score), 4);
            f.write(reinterpret_cast<char*>(&wave), 4);
        }
    }

    static Save_Data loadHighScore()
    {
        Save_Data d;
        std::ifstream f(SCORE_FILE, std::ios::binary);
        if (!f)
        {
            return d;
        }
        int magic = 0;
        f.read(reinterpret_cast<char*>(&magic), 4);
        if (magic != 0x54445346)
        {
            return d;
        }
        f.read(reinterpret_cast<char*>(&d.highScore), 4);
        f.read(reinterpret_cast<char*>(&d.highWave), 4);
        return d;
    }

    // Quick save (gold/lives/wave for resume)
    static void quickSave(int gold, int lives, int wave)
    {
        std::ofstream f(SAVE_FILE, std::ios::binary);
        if (!f)
        {
            return;
        }
        int magic = 0x54445353; // "TDSS"
        f.write(reinterpret_cast<char*>(&magic), 4);
        f.write(reinterpret_cast<char*>(&gold), 4);
        f.write(reinterpret_cast<char*>(&lives), 4);
        f.write(reinterpret_cast<char*>(&wave), 4);
    }

    static bool hasQuickSave()
    {
        std::ifstream f(SAVE_FILE, std::ios::binary);
        return f.good();
    }

    static void deleteSave()
    {
        std::remove(SAVE_FILE.c_str());
    }
};

const std::string System_Save::SAVE_FILE = "save_game.bin";
const std::string System_Save::SCORE_FILE = "highscore.bin";

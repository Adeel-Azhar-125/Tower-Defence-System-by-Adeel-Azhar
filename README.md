# Tower Defense System

A fantasy-themed Tower Defense game built in **C++** using **SFML 2.x**, developed as an OOP project at the National University of Computing & Emerging Sciences (NUCES/FAST).

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [GUI Library: SFML](#gui-library-sfml)
  - [What SFML Provides](#what-sfml-provides)
  - [Installation](#installation)
- [Building the Project](#building-the-project)
- [Controls](#controls)
- [Gameplay](#gameplay)
  - [Towers](#towers)
  - [Enemies](#enemies)
  - [Wave System](#wave-system)
  - [Economy](#economy)
- [Save System](#save-system)
- [Known Issues & Limitations](#known-issues--limitations)

---

## Overview

**Fantasy Tower Defense** is a single-player, top-down tower defense game. Players place towers on a tile grid to stop waves of fantasy enemies from reaching the exit. Defeat all 7 waves to win. The game features animated sprites, sound effects, a HUD with tower management, high score persistence, and fullscreen/windowed toggle.

---

## Features

- 7 progressive enemy waves, each increasing in difficulty
- 5 tower types with up to 3 upgrade levels each
- 5 enemy types including a Boss with regeneration and split mechanics
- Animated sprite-sheet rendering for all towers and enemies
- Full sound effects for firing, enemy death, wave start, victory, and more
- Particle effects on enemy death
- High score saved to disk between sessions
- Fullscreen / windowed toggle (`F11`)
- Mute / unmute toggle (`M`)
- Letterbox rendering that maintains 16:9 aspect ratio at any window size
- Flash messages for game events (wave bonuses, pausing, etc.)
- Fallback shape rendering if sprite assets fail to load

---

## Project Structure

```
Tower Defence System/
├── Tower Defence System.cpp     # Entry point (main)
├── Application_file.h           # Top-level app class: window, game loop, state machine
├── Screen_Manager_file.h        # Loading, main menu, how-to-play, game-over, win screens
├── Game_State_file.h            # Core in-game logic: placement, update, render
├── Constants_file.h             # All tunable constants (window size, costs, colors, etc.)
├── Map_file.h                   # Tile grid (26x13) and S-shaped enemy path / waypoints
├── Enemy_file.h                 # Entity base → Enemy base → 5 enemy types
├── Tower_file.h                 # Entity base → Tower base → 5 tower types
├── Projectile_file.h            # Bullet/projectile logic (5 projectile kinds)
├── Wave_Manager_file.h          # Wave scheduling and enemy spawning
├── HUD_file.h                   # In-game HUD: stats bar, shop buttons, tower info panel
├── Sprite_Manager_file.h        # Animated sprite-sheet wrapper
├── Assest_file.h                # Singleton asset manager for textures and sounds
├── Dynamic_Array_file.h         # Custom resizable array (replaces std::vector)
├── System_Saving_file.h         # Binary file I/O for high score and quick save
├── assets/
│   ├── enemies/                 # goblin, orc, troll, darkknight, dragon (PNG sprite sheets)
│   ├── towers/                  # archer, mage, paladin, wizard, archmage (PNG sprite sheets)
│   ├── ui/                      # Panel, HP bar, tower button images
│   └── sounds/                  # WAV sound effects (cannon, death, victory, etc.)
├── include/SFML/                # SFML 2.x headers (bundled)
├── lib/                         # SFML static/dynamic .lib files (Windows x64)
├── x64/Debug/                   # Debug build output + SFML DLLs
├── x64/Release/                 # Release build output + SFML DLLs
├── assi.sln                     # Visual Studio solution file
└── assi.vcxproj                 # Visual Studio project file
```

---

## GUI Library: SFML

This project uses **SFML (Simple and Fast Multimedia Library) version 2.6.x** for all graphics, audio, and windowing.

### What SFML Provides

| Module | Usage in this project |
|---|---|
| `sfml-graphics` | Window creation, sprite/shape rendering, text, views |
| `sfml-audio` | Loading and playing `.wav` sound effects |
| `sfml-window` | Event handling (keyboard, mouse, resize) |
| `sfml-system` | Clock, Vector2f, timing |

### Installation

> **Note:** The repository already bundles pre-compiled SFML 2.6 headers and `.lib`/`.dll` files under `include/` and `lib/` for Windows x64. If you are opening the Visual Studio solution on Windows, **no separate SFML install is required** — just ensure the DLLs in `x64/Debug/` or `x64/Release/` stay alongside the executable.

#### Option A — Use the Bundled SFML (Windows, recommended)

1. Open `assi.sln` in **Visual Studio 2022** (v143 toolset).
2. The project already has include paths and linker settings configured.
3. Build → Run. The SFML DLLs (`sfml-graphics-d-2.dll`, `openal32.dll`, etc.) are already in the output directories.

#### Option B — Install SFML Yourself (any platform)

1. Download SFML 2.6 from [https://www.sfml-dev.org/download.php](https://www.sfml-dev.org/download.php) for your compiler and OS.
2. Extract to a known location, e.g. `C:/SFML-2.6/`.
3. In Visual Studio project properties:
   - **C/C++ → Additional Include Directories:** add `C:/SFML-2.6/include`
   - **Linker → Additional Library Directories:** add `C:/SFML-2.6/lib`
   - **Linker → Input → Additional Dependencies:** add the required libs:
     ```
     sfml-graphics-d.lib
     sfml-audio-d.lib
     sfml-window-d.lib
     sfml-system-d.lib
     sfml-main-d.lib
     openal32.lib
     ```
     (Use non `-d` suffixed names for Release builds.)
4. Copy the SFML `.dll` files into the same folder as the compiled `.exe`.

#### Linux / macOS (manual setup)

```bash
# Ubuntu/Debian
sudo apt install libsfml-dev

# macOS (Homebrew)
brew install sfml
```

Then compile with:

```bash
g++ -std=c++17 "Tower Defence System.cpp" -o tower_defense \
    -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system
```

---

## Building the Project

**Requirements:**
- Windows 10/11 (tested)
- Visual Studio 2022 with the **Desktop development with C++** workload
- No additional dependencies beyond the bundled SFML files

**Steps:**
1. Extract the project zip.
2. Open `Tower Defence System/assi.sln` in Visual Studio 2022.
3. Select **x64 | Release** (or Debug) from the configuration dropdown.
4. Press `Ctrl+Shift+B` to build.
5. Run the executable from `x64/Release/assi.exe`.

> The working directory must be the project root (where `assets/` lives), otherwise textures and sounds will not load.

---

## Controls

| Key / Action | Effect |
|---|---|
| **Left Click** (grass tile) | Place the selected tower |
| **Left Click** (existing tower) | Select / inspect tower |
| **Right Click** | Deselect / cancel placement |
| **N** | Start next wave |
| **U** | Upgrade selected tower |
| **X** | Sell selected tower (60% refund) |
| **P** | Pause / Resume |
| **Escape** | Deselect tower; return to main menu |
| **R** (Game Over/Win) | Restart game |
| **F11** | Toggle fullscreen / windowed |
| **M** | Mute / Unmute all sounds |

---

## Gameplay

### Towers

| Name (In-game) | Type | Cost | Damage | Range | Fire Rate | Special |
|---|---|---|---|---|---|---|
| Archer | Cannon Tower | $100 | 80 | 130 | 0.8/s | High single-target damage |
| Mage | Sniper Tower | $120 | 120 | 240 | 0.5/s | Very long range |
| Paladin | Machine Gun | $80 | 15 | 110 | 5/s | Rapid fire |
| Wizard | Slow Tower | $90 | — | — | — | Slows nearby enemies |
| Archmage | Tesla Tower | $150 | — | — | — | Chains lightning to up to 4 enemies |

All towers support **3 upgrade levels** (each level: +35% damage, +10% range, +15% fire rate). Sell any tower for **60% of its original cost**.

### Enemies

| Fantasy Name | Mechanic Type | HP | Speed | Reward |
|---|---|---|---|---|
| Goblin | Basic Enemy | 50 | 70 | $10 |
| Orc Warrior | Fast Enemy | 25 | 120 | $15 |
| Troll | Tank Enemy | 500 | 30 | $30 |
| Dark Knight | Flying Enemy | 60 | 90 | $20 |
| Dragon | Boss Enemy | High | Moderate | $50 |

- **Flying Enemy** bypasses the path and flies straight to the exit.
- **Boss Enemy** regenerates HP over time and splits into smaller enemies at 50% HP.
- All enemies have animated sprite-sheet rendering and a color-coded HP bar (green → yellow → red).

### Wave System

There are **7 waves** of increasing difficulty. HP and speed multipliers scale up with each wave. Waves must be started manually with the **Next Wave** button or the **N** key. Completing a wave earns a gold bonus:

> Wave Bonus = 30 + (wave number × 15) gold

### Economy

| Item | Value |
|---|---|
| Starting gold | 200 |
| Starting lives | 20 |
| Selling a tower | 60% of base cost |
| Enemy escaping (reaching exit) | −1 life |
| Losing all lives | Game Over |

---

## Save System

- **High Score** is saved automatically to `highscore.bin` when the game is won.
- The save file uses a binary format with a magic number (`TDSF`) for validation.
- High score is displayed in the HUD and persists across game sessions.
- A **quick save** slot (`save_game.bin`) is written during gameplay but is deleted on game over or victory; it is intended for resume functionality.

---

## Known Issues & Limitations

### Platform
- The project is **Windows-only** as shipped. The font loader hardcodes `C:/Windows/Fonts/Arial.ttf`. On Linux or macOS this path will fail and all in-game text will be invisible (no fallback font is bundled).
- Build configuration targets **x64 Windows** with the MSVC v143 toolset. Porting to GCC/Clang requires manual project setup.

### Gameplay & Balance
- **Only one map** is included. There is no map selection or procedural generation.
- **Resume game** is partially implemented — a save slot exists but the full enemy/tower state is not serialized; only gold, lives, and wave number would be restorable.
- **Flying enemies** skip the tile-based path entirely; a well-placed tower near the exit can cover their straight-line flight, making them trivially countered once the player learns this.
- Waves 6 and 7 reuse the same spawn groups as Wave 5 with minor additions, making the final waves feel repetitive.
- The **How To Play** screen labels enemies by tower names (Archer, Mage, Paladin, Wizard, Archmage) instead of their in-game fantasy enemy names (Goblin, Orc, etc.), causing a mismatch between the instructions and actual gameplay.

### Technical
- `Dynamic_Array` (the custom `std::vector` replacement) uses `operator[]` without bounds checking in hot paths; out-of-bounds access is undefined behavior.
- The **Tesla Tower** chain-lightning behavior and the **Slow Tower** area-of-effect logic are referenced in the `How To Play` screen but their full multi-target implementations depend on code paths not fully visible in the header files provided.
- Sound playback uses `stop()` + `play()` on a single `sf::Sound` instance per sound type; overlapping sounds of the same type (e.g., rapid machine-gun fire) will cut each other off.
- Asset paths are **relative to the working directory**. Running the executable from a different directory than the project root will cause all sprites and sounds to silently fail to load (fallback shapes and no audio will be used instead).
- The high score save file (`highscore.bin`) and quick save (`save_game.bin`) are written to the **working directory**, not a user data folder, which may cause permission issues if the game is installed in `Program Files`.
- The `const_cast` used inside `HUD::draw()` to update button rectangles is a code smell; the mutable state should instead be tracked with `mutable` member variables.
- There is no frame-rate-independent cap on the delta time cap beyond a 0.1-second clamp, which may cause minor physics glitches if the frame rate drops severely.

---

## Author

**Muhammad Adeel Azhar**  
OOP Project — National University of Computing & Emerging Sciences (NUCES/FAST)

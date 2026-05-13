#pragma once
#include "Constants_file.h"
#include "Dynamic_Array_file.h"
#include <SFML/Graphics.hpp>

// Tile types
enum class TileType { GRASS, PATH, BLOCKED };

// Map — holds grid + way_points
class Map
{
public:
    TileType grid[Cfg::GRID_ROWS][Cfg::GRID_COLS];

    // World-space way_points along the path (centre of each tile)
    Dynamic_Array<sf::Vector2f> way_points;

    Map()
    {
        buildMap();
    }

    bool is_Placeable(int col, int row) const
    {
        if (col < 0 || col >= Cfg::GRID_COLS)
            return false;
        if (row < 0 || row >= Cfg::GRID_ROWS)
            return false;
        return grid[row][col] == TileType::GRASS;
    }

    sf::Vector2f tileCenter(int col, int row) const
    {
        return {
            Cfg::MAP_X + col * Cfg::TILE + Cfg::TILE * 0.5f,
            Cfg::MAP_Y + row * Cfg::TILE + Cfg::TILE * 0.5f
        };
    }

    void draw(sf::RenderWindow& win) const
    {
        sf::RectangleShape tile(sf::Vector2f(Cfg::TILE - 1.f, Cfg::TILE - 1.f));

        for (int r = 0; r < Cfg::GRID_ROWS; ++r)
        {
            for (int c = 0; c < Cfg::GRID_COLS; ++c)
            {
                tile.setPosition(
                    Cfg::MAP_X + c * Cfg::TILE + 0.5f,
                    Cfg::MAP_Y + r * Cfg::TILE + 0.5f
                );

                switch (grid[r][c])
                {
                case TileType::GRASS:
                    tile.setFillColor(Cfg::COL_GRASS());
                    tile.setOutlineColor(sf::Color(30, 60, 30));
                    tile.setOutlineThickness(1.f);
                    break;

                case TileType::PATH:
                    tile.setFillColor(Cfg::COL_PATH());
                    tile.setOutlineColor(sf::Color(140, 100, 40));
                    tile.setOutlineThickness(1.f);
                    break;

                case TileType::BLOCKED:
                    tile.setFillColor(sf::Color(40, 30, 50));
                    tile.setOutlineColor(sf::Color(80, 60, 90));
                    tile.setOutlineThickness(1.f);
                    break;
                }

                win.draw(tile);
            }
        }

        // Draw waypoint path line for clarity
        if (way_points.size() > 1)
        {
            for (int i = 0; i < way_points.size() - 1; ++i)
            {
                sf::Vertex line[2] =
                {
                    sf::Vertex(way_points[i],     sf::Color(255, 255, 255, 30)),
                    sf::Vertex(way_points[i + 1], sf::Color(255, 255, 255, 30))
                };
                win.draw(line, 2, sf::Lines);
            }
        }

        // Entrance marker (green dot)
        if (way_points.size() >= 2)
        {
            sf::CircleShape marker(10.f);
            marker.setOrigin(10.f, 10.f);
            marker.setFillColor(sf::Color(0, 255, 100, 200));
            marker.setPosition(way_points[0]);
            win.draw(marker);

            // Exit marker (red dot)
            marker.setFillColor(sf::Color(255, 60, 60, 200));
            marker.setPosition(way_points[way_points.size() - 1]);
            win.draw(marker);
        }
    }

private:
    void buildMap()
    {
        // Initialize every tile to GRASS
        for (int r = 0; r < Cfg::GRID_ROWS; ++r)
            for (int c = 0; c < Cfg::GRID_COLS; ++c)
                grid[r][c] = TileType::GRASS;

        // ── S-shaped path through the grid ──────────────────
        // Path tile coordinates: (col, row)

        // Segment 1: Enter from left at row 2, go right to col 5
        setPathRow(2, 0, 5);

        // Segment 2: Turn down from row 2 to row 7 at col 5
        setPathCol(5, 2, 7);

        // Segment 3: Go right from col 5 to col 10 at row 7
        setPathRow(7, 5, 10);

        // Segment 4: Turn up from row 7 to row 3 at col 10
        setPathCol(10, 3, 7);

        // Segment 5: Go right from col 10 to col 16 at row 3
        setPathRow(3, 10, 16);

        // Segment 6: Turn down from row 3 to row 10 at col 16
        setPathCol(16, 3, 10);

        // Segment 7: Go right from col 16 to col 25 at row 10
        // (extended to col 25 to fill the full 26-column screen width)
        setPathRow(10, 16, 25);

        // ── Waypoints (corner positions enemies follow) ──────
        way_points.push_back(tileCenter(0, 2));   // entry
        way_points.push_back(tileCenter(5, 2));   // corner 1
        way_points.push_back(tileCenter(5, 7));   // corner 2
        way_points.push_back(tileCenter(10, 7));   // corner 3
        way_points.push_back(tileCenter(10, 3));   // corner 4
        way_points.push_back(tileCenter(16, 3));   // corner 5
        way_points.push_back(tileCenter(16, 10));  // corner 6
        way_points.push_back(tileCenter(25, 10));  // exit
    }

    // Paint a horizontal strip of PATH tiles
    void setPathRow(int row, int colStart, int colEnd)
    {
        for (int c = colStart; c <= colEnd; ++c)
            grid[row][c] = TileType::PATH;
    }

    // Paint a vertical strip of PATH tiles
    void setPathCol(int col, int rowStart, int rowEnd)
    {
        for (int r = rowStart; r <= rowEnd; ++r)
            grid[r][col] = TileType::PATH;
    }
};
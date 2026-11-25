/* Saurav Savalajkar
 * w x h Tile-based grid
 * Input to procedural generation algorithms
 */
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

// Different Tiles
enum class TileType : std::uint8_t { Empty, Stone, Moss, Water, Crystal, Spike };

struct Grid {
    int width;
    int height;
    std::vector<TileType> tiles;  

    Grid(int w, int h, TileType fill = TileType::Stone)
        : width(w), height(h), tiles(static_cast<std::size_t>(w) * h, fill) {}

    bool inBounds(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

    // Positioning
    TileType& at(int x, int y) {
        return tiles[static_cast<std::size_t>(y) * width + x];
    }
    TileType at(int x, int y) const {
        return tiles[static_cast<std::size_t>(y) * width + x];
    }
};

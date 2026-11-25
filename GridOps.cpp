/* Maddex Pure
 * Useful Functions for Operating on Grids
 * Adapted from Random Walk Functionality */

#include "Grid.h"
#include "GridOps.h"
#include <utility>
#include <vector>

// At (x, y), how many nearby 'type' tiles in a square area of 'radius'
int adjacent(const int x, const int y, const int radius, TileType type, const Grid& grid) {
    int adjacent = 0;
    for (int yChange = radius * -1; yChange <= radius; ++yChange) {
        for (int xChange = radius * -1; xChange <= radius; ++xChange) {
            if (grid.inBounds(x + xChange, y + yChange)) {
                if (grid.at(x + xChange, y + yChange) == type) {
                    adjacent++;
                }
            }
        }
    }
    return adjacent;
}

// Returns vector of all tile positions touching (x, y) of type 'type' in WASD directions
std::vector<std::pair<int, int>> getTouching(const int x, const int y, TileType type, const Grid& grid) {
    std::vector<std::pair<int, int>> listTouching;
    if (grid.inBounds(x + 1, y) && grid.at(x + 1, y) == type) listTouching.emplace_back(x + 1, y);
    if (grid.inBounds(x - 1, y) && grid.at(x - 1, y) == type) listTouching.emplace_back(x - 1, y);
    if (grid.inBounds(x, y + 1) && grid.at(x, y + 1) == type) listTouching.emplace_back(x, y + 1);
    if (grid.inBounds(x, y - 1) && grid.at(x, y - 1) == type) listTouching.emplace_back(x, y - 1);
    return listTouching;
}

// Tests if (x, y) is touching 'type' tile in any cardinal direction (WASD)
bool touching(const int x, const int y, TileType type, const Grid& grid) {
    return
        (grid.inBounds(x + 1, y) && grid.at(x + 1, y) == type) ||
        (grid.inBounds(x - 1, y) && grid.at(x - 1, y) == type) ||
        (grid.inBounds(x, y + 1) && grid.at(x, y + 1) == type) ||
        (grid.inBounds(x, y - 1) && grid.at(x, y - 1) == type);
}
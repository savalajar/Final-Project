/* Maddex Pure
Random Walk Pathfinding Algorithm
and Accompanying Functions */

#include <limits>
#include <map>
#include <set>
#include <stack>
#include <random>
#include <vector>
#include "Grid.h"
#include "RandomWalk.h"

/* ========== HELPERS ========== */

bool canStep(const int x, const int y, const std::set<std::pair<int, int>>& touched, const Grid& grid);

bool touching(const int x, const int y, TileType type, const Grid& grid);

int adjacent(const int x, const int y, const int radius, TileType type, const Grid& grid);

void decorate(Grid& grid, const RWParams params, std::mt19937& randomDouble);


/* ======== RANDOM WALK ======== */
void generateRandomWalk(Grid& grid, const RWParams params, std::uint32_t seed) {

    // Random Walk pathfinding
    std::mt19937 randomInt(seed);

    // favorUndiscovered heuristic + decor
    std::uint32_t seed2 = 1111;
    std::mt19937 randomDouble(seed2);
    std::uniform_real_distribution<double> gen(0.0, 1.0);

    // Initialize starting spot in the middle
    int x = grid.width / 2;
    int y = grid.height / 2;
    grid.at(x, y) = TileType::Empty;

    // Create structures to store path and touched tiles
    std::set<std::pair<int, int>> touched; // Which tiles the walk has already been to
    std::stack<std::pair<int, int>> path; // Keeps track of previous steps for backtracking
    touched.emplace(x, y);
    path.emplace(x, y);

    // Keep track of how long the walk is
    double currentFill = touched.size() / (static_cast<double>(grid.width) * grid.height);

    // Run the favorUndiscovered (smart walk) heuristic only if specified
    if (params.favorUndiscovered) {
        while (currentFill < params.fillPercent) {
            // List of valid directions to move in: pair<x, y>
            std::vector<std::pair<int, int>> validSteps;
            if (canStep(x + 1, y, touched, grid)) { validSteps.emplace_back(x + 1, y); } // Right
            if (canStep(x - 1, y, touched, grid)) { validSteps.emplace_back(x - 1, y); } // Left
            if (canStep(x, y - 1, touched, grid)) { validSteps.emplace_back(x, y - 1); } // Up
            if (canStep(x, y + 1, touched, grid)) { validSteps.emplace_back(x, y + 1); } // Down

            if (validSteps.empty()) { // Stuck, no valid steps to make
                path.pop(); // Go back one step
                x = path.top().first;
                y = path.top().second;
                continue;
            }
            /* Favor paths with more stone:
             * 1. What are the neighboring stones at the valid steps?
             * 2. Keep only the steps with the highest adjacent stones
             * 3. If 2+ with same stone neighbor count, randomly pick 1
             * */
            else {
                if (gen(randomDouble) < params.favorUndiscoveredChance) { // Only favor undiscovered areas by chance
                    int maxAdjacentStones = std::numeric_limits<int>::min();
                    for (auto it = validSteps.begin(); it != validSteps.end(); ++it) {
                        int stepAdjacentStones = adjacent(it->first, it->second, 1, TileType::Stone, grid);
                        maxAdjacentStones = stepAdjacentStones > maxAdjacentStones ? stepAdjacentStones : maxAdjacentStones;
                    }
                    for (auto it = validSteps.begin(); it != validSteps.end();) {
                        if (adjacent(it->first, it->second, 1, TileType::Stone, grid) < maxAdjacentStones) {
                            it = validSteps.erase(it);
                        }
                        else {
                            ++it;
                        }
                    }
                }
            }

            // Remaining potential steps have the max amount of adjacent stones
            std::uniform_int_distribution<> range(0, validSteps.size() - 1);
            std::pair<int, int> nextPosition = validSteps[range(randomInt)];
            x = nextPosition.first;
            y = nextPosition.second;
            grid.at(x, y) = TileType::Empty;
            touched.emplace(x, y);
            path.emplace(x, y);

            // Update fill percentage
            currentFill = touched.size() / (static_cast<double>(grid.width) * grid.height);
        }
    }
    else {
        while (currentFill < params.fillPercent) {
            // List of valid directions to move in: pair<x, y>
            std::vector<std::pair<int, int>> validSteps;
            if (canStep(x + 1, y, touched, grid)) { validSteps.emplace_back(x + 1, y); } // Right
            if (canStep(x - 1, y, touched, grid)) { validSteps.emplace_back(x - 1, y); } // Left
            if (canStep(x, y - 1, touched, grid)) { validSteps.emplace_back(x, y - 1); } // Up
            if (canStep(x, y + 1, touched, grid)) { validSteps.emplace_back(x, y + 1); } // Down

            if (validSteps.empty()) { // Stuck, no valid steps to make
                path.pop(); // Go back one step
                x = path.top().first;
                y = path.top().second;
                continue;
            }

            // Determine the next step randomly
            std::uniform_int_distribution<> range(0, validSteps.size() - 1);
            std::pair<int, int> nextPosition = validSteps[range(randomInt)];
            x = nextPosition.first;
            y = nextPosition.second;
            grid.at(x, y) = TileType::Empty;
            touched.emplace(x, y);
            path.emplace(x, y);

            // Update fill percentage
            currentFill = touched.size() / (static_cast<double>(grid.width) * grid.height);
        }
    }

    // Decorate only if specified.
    if (params.addDecor) decorate(grid, params, randomDouble);
}


/* ========== HELPERS ========== */

// Validate if a step is possible or not
bool canStep(const int x, const int y, const std::set<std::pair<int, int>>& touched, const Grid& grid) {
    return grid.inBounds(x, y) && !touched.count(std::pair<int, int>(x, y));
}

// Tests if 'type' tile is touching tile (x, y) in cardinal directions (WASD)
bool touching(const int x, const int y, TileType type, const Grid& grid) {
    return
        grid.at(x + 1, y) == type ||
        grid.at(x - 1, y) == type ||
        grid.at(x, y + 1) == type ||
        grid.at(x, y - 1) == type;
}

// At (x, y), how many nearby 'type' tiles in an area of 'radius'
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

// Add non-empty features to the map. Takes a seeded mersenne-twister for random tile assignment.
void decorate(Grid& grid, const RWParams params, std::mt19937& randomDouble) {
    std::uniform_real_distribution<double> gen(0.0, 1.0);
    // Non-stone features: rarest first
    /* Rarity: Crystal > Water > Moss > Spike
     * [0.00 - crystalChance)           Crystal
     * [crystalChance - waterChance)    Water
     * [waterChance - mossChance)       Moss
     * [mossChance - spikeChance)       Spike
     * First evaluate if random hit, then check if the position meets material criteria */

    for (int ypos = 0; ypos < grid.height; ++ypos) {
        for (int xpos = 0; xpos < grid.width; ++xpos) {
            TileType& tile = grid.at(xpos, ypos);
            double randomNum = gen(randomDouble);
            int adjacentStones = adjacent(xpos, ypos, 1, TileType::Stone, grid);

            if (randomNum < params.crystalRange && adjacentStones >= 4) {
                tile = TileType::Crystal;
            }
            else if (params.crystalRange <= randomNum && randomNum < params.waterRange) {
                if (adjacentStones >= 3 && adjacent(xpos, ypos, 1, TileType::Empty, grid) >= 1) tile = TileType::Water;
            }
            else if (params.waterRange <= randomNum && randomNum < params.mossRange) {
                if (adjacent(xpos, ypos, 2, TileType::Water, grid) >= 1) {
                    if (touching(xpos, ypos, TileType::Stone, grid)) tile = TileType::Moss;
                }
            }
            else if (params.mossRange <= randomNum && randomNum < params.spikeRange) {
                tile = TileType::Spike;
            }
        }
    }
}

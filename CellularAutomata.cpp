// Saurav's generation algorithm: cave-style maps via cellular automata.
#include "CellularAutomata.h"
#include <random>
#include <utility>

namespace {  


int countStoneNeighbors(const Grid& g, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;  
            int nx = x + dx;
            int ny = y + dy;
            if (!g.inBounds(nx, ny) || g.at(nx, ny) == TileType::Stone) {
                ++count;
            }
        }
    }
    return count;
}

bool isBorder(const Grid& g, int x, int y) {
    return x == 0 || y == 0 || x == g.width - 1 || y == g.height - 1;
}

}  

void generateCellular(Grid& grid, const CAParams& params, std::uint32_t seed) {
    std::mt19937 rng(seed);  
    std::uniform_real_distribution<double> roll(0.0, 1.0);

    // Probability fill%
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            bool stone = isBorder(grid, x, y) || roll(rng) < params.fillPercent;
            grid.at(x, y) = stone ? TileType::Stone : TileType::Empty;
        }
    }

    Grid next(grid.width, grid.height);
    for (int pass = 0; pass < params.smoothingPasses; ++pass) {
        for (int y = 0; y < grid.height; ++y) {
            for (int x = 0; x < grid.width; ++x) {
                int n = countStoneNeighbors(grid, x, y);
                if (isBorder(grid, x, y) || n >= params.wallThreshold) {
                    next.at(x, y) = TileType::Stone;
                } else if (n < params.wallThreshold - 1) {
                    next.at(x, y) = TileType::Empty;
                } else {
                    next.at(x, y) = grid.at(x, y);
                }
            }
        }
        std::swap(grid.tiles, next.tiles);  
    }

    if (!params.decor) return;

    // Decor
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            TileType& t = grid.at(x, y);
            if (t != TileType::Empty) continue;
            double r = roll(rng);
            if (r < params.crystalChance) {
                t = TileType::Crystal;
            } else if (r < params.crystalChance + params.waterChance) {
                t = TileType::Water;
            } else if (r < params.crystalChance + params.waterChance + params.spikeChance) {
                t = TileType::Spike;
            } else if (countStoneNeighbors(grid, x, y) >= 3) {
                t = TileType::Moss;  
            }
        }
    }
}

CAParams makeCAParams(char difficulty, bool decor) {
    CAParams p;           // start from the Medium defaults
    p.decor = decor;

    if (difficulty == 'e') {       // Easy: more open space, fewer hazards
        p.fillPercent   = 0.42;
        p.spikeChance   = 0.005;
        p.crystalChance = 0.015;
    } else if (difficulty == 'h') { // Hard: tighter caves, more hazards
        p.fillPercent   = 0.48;
        p.spikeChance   = 0.03;
        p.crystalChance = 0.005;
    }
    // 'm' (Medium) keeps the defaults
    return p;
}
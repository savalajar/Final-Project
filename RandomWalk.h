/*
Maddex Pure
Random Walk Pathfinding Algorithm
And Accompanying Functions
*/
#pragma once

#include "Grid.h"
#include <set>
#include <utility>

enum class Difficulty : std::uint8_t { EASY, MEDIUM, HARD };

// Medium difficulty by default
struct RWParams {
    bool addDecor = true;
    bool favorUndiscovered = true;
    double favorUndiscoveredChance = 0.6;
    double fillPercent;
    double crystalRange;
    double waterRange;
    double mossRange;
    double spikeRange;

    RWParams(Difficulty d = Difficulty::MEDIUM) {
        switch (d) {
            case Difficulty::EASY:
                fillPercent = 0.5;
                crystalRange = 0.04;
                waterRange = 0.11;
                mossRange = 0.35;
                spikeRange = 0.36;
                break;
            case Difficulty::MEDIUM:
                fillPercent = 0.3;
                crystalRange = 0.02;
                waterRange = 0.09;
                mossRange = 0.33;
                spikeRange = 0.35;
                break;
            case Difficulty::HARD:
                fillPercent = 0.15;
                crystalRange = 0.01;
                waterRange = 0.08;
                mossRange = 0.32;
                spikeRange = 0.36;
                break;
            default:
                throw std::runtime_error("Unknown difficulty provided. Check RWParams constructor.");
        }
    }
};

bool canStep(const int x, const int y, const std::set<std::pair<int, int>>& touched, const Grid& grid);

bool touching(const int x, const int y, TileType type, const Grid& grid);

int adjacent(const int x, const int y, const int radius, TileType type, const Grid& grid);

void generateRandomWalk(Grid& grid, const RWParams params, std::uint32_t seed);
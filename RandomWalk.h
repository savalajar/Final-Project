/*
Maddex Pure
Random Walk Pathfinding Algorithm
*/
#pragma once

#include "Grid.h"
#include <set>
#include <utility>

struct RWParams {
    double fillPercent = 0.3;
};

bool canStep(const int x, const int y, const std::set<std::pair<int, int>>& touched, const Grid& grid);

void generateRandomWalk(Grid& grid, const RWParams params, std::uint32_t seed);
/* Maddex Pure
 * Useful Functions for Operating on Grids
 * Adapted from Random Walk Functionality */

#pragma once

#include "Grid.h"
#include <utility>
#include <vector>

int adjacent(int x, int y, int radius, TileType type, const Grid& grid);

std::vector<std::pair<int, int>> getTouching(int x, int y, TileType type, const Grid& grid);

bool touching(int x, int y, TileType type, const Grid& grid);
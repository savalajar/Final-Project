/* Maddex Pure
 * Useful Functions for Operating on Grids */

#pragma once

#include "Grid.h"

bool touching(const int x, const int y, TileType type, const Grid& grid);

int adjacent(const int x, const int y, const int radius, TileType type, const Grid& grid);
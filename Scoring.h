/* Maddex Pure
 * Heuristic Scoring Algorithm
 * for Procedurally Generated Grids
 * (Compatible only with non-decorated grids) */

#pragma once

#include "Grid.h"
#include <cstdint>
#include <vector>

namespace Metric {
    enum Type : std::uint8_t { CONNECTEDNESS, COMPLETENESS, OVERALL};
}

std::vector<double> score(const Grid& grid);
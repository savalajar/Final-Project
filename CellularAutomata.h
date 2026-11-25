// Saurav's generation algorithm: cave-style maps via cellular automata.
#pragma once
#include "Grid.h"
#include <cstdint>

// Chances
struct CAParams {
    double fillPercent   = 0.45;  
    int smoothingPasses  = 5;     
    int wallThreshold    = 5;     
    double crystalChance = 0.01;  
    double waterChance   = 0.02;  
    double spikeChance  = 0.01;
    bool decor           = true;  
};


CAParams makeCAParams(char difficulty, bool decor);

void generateCellular(Grid& grid, const CAParams& params, std::uint32_t seed);

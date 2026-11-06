#pragma once

#include <cstdint>
#include <string>

// Runs Cellular Automata repeatedly and writes each run's results to a CSV.
// Returns 0 on success and 1 on failure.
int runCellularBatch(int runs,
                     int mapSize,
                     std::uint32_t firstSeed,
                     const std::string& csvPath);

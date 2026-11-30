#pragma once

#include <cstdint>
#include <string>

// Does not modify the interactive map viewer or the existing generators.
// Returns 0 for success, 1 for invalid parameters / file errors.
int runBatchFromArgs(int argc, char* argv[]);

// Legacy entry point used by an earlier version of this project's main_1.cpp.
// Kept for compatibility with Moises's original benchmarking pull request.
int runCellularBatch(int runs, int mapSize, std::uint32_t firstSeed,
                     const std::string& csvPath);

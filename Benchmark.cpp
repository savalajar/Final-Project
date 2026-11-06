#include "Benchmark.h"

#include "CellularAutomata.h"
#include "Grid.h"

#include <array>
#include <chrono>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

namespace {

std::array<std::size_t, 6> countTileTypes(const Grid& grid) {
    // The order is defined by TileType in your team's Grid.h:
    // Empty, Stone, Moss, Water, Crystal, Spike.
    std::array<std::size_t, 6> counts{};
    for (TileType type : grid.tiles) {
        const std::size_t index = static_cast<std::size_t>(type);
        if (index < counts.size()) {
            ++counts[index];
        }
    }
    return counts;
}

} // namespace

int runCellularBatch(int runs,
                     int mapSize,
                     std::uint32_t firstSeed,
                     const std::string& csvPath) {
    if (runs < 1 || mapSize < 1) {
        std::cerr << "Error: runs and map size must be positive.\n";
        return 1;
    }

    std::ofstream csv(csvPath.c_str());
    if (!csv) {
        std::cerr << "Error: could not open " << csvPath << " for writing.\n";
        return 1;
    }

    // The scoring fields are deliberately blank for now. Maddex's scoring
    // functions have not been provided yet; these values must NOT be guessed.
    csv << "algorithm,run,seed,width,height,total_tiles,generation_ms,"
        << "empty,stone,moss,water,crystal,spike,"
        << "traversability_score,difficulty_score,overall_score,valid\n";
    csv << std::fixed << std::setprecision(6);

    CAParams params; // Use the team's default Cellular Automata settings.
    double totalMs = 0.0;
    double minMs = std::numeric_limits<double>::max();
    double maxMs = 0.0;

    for (int run = 0; run < runs; ++run) {
        const std::uint32_t seed = firstSeed + static_cast<std::uint32_t>(run);
        Grid grid(mapSize, mapSize);

        // Time generation only; do not include allocation, counting,
        // scoring, console display, or CSV writing in the measurement.
        const auto start = std::chrono::steady_clock::now();
        generateCellular(grid, params, seed);
        const auto finish = std::chrono::steady_clock::now();
        const double elapsedMs =
            std::chrono::duration<double, std::milli>(finish - start).count();

        const auto counts = countTileTypes(grid);
        const std::size_t tileCount = grid.tiles.size();

        csv << "CellularAutomata," << (run + 1) << ',' << seed << ','
            << grid.width << ',' << grid.height << ',' << tileCount << ','
            << elapsedMs;
        for (std::size_t count : counts) {
            csv << ',' << count;
        }
        csv << ",,,,\n"; // Scores/validity pending Maddex's scoring API.
        if (!csv) {
            std::cerr << "Error: could not write to " << csvPath << ".\n";
            return 1;
        }

        totalMs += elapsedMs;
        if (elapsedMs < minMs) minMs = elapsedMs;
        if (elapsedMs > maxMs) maxMs = elapsedMs;
    }

    csv.close();
    if (!csv) {
        std::cerr << "Error: could not finish writing " << csvPath << ".\n";
        return 1;
    }

    std::cout << "Batch complete: " << runs << " Cellular Automata runs at "
              << mapSize << 'x' << mapSize << "\n"
              << std::fixed << std::setprecision(3)
              << "Average generation time: " << (totalMs / runs) << " ms\n"
              << "Minimum generation time: " << minMs << " ms\n"
              << "Maximum generation time: " << maxMs << " ms\n"
              << "CSV saved: " << csvPath << "\n"
              << "Scoring columns are empty until Maddex's scorer is integrated.\n";
    return 0;
}

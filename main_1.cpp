#include "CellularAutomata.h"
#include "Display.h"
#include "Grid.h"
#include <array>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include "Benchmark.h"

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--batch") {
        if (argc !=5) {
            std::cerr << "Usage: ./mapgen --batch RUNS SIZE SEED\n";
            return 1;
        }

        return runCellularBatch(
            std::stoi(argv[2]),
            std::stoi(argv[3]),
            static_cast<std::uint32_t>(std::stoul(argv[4])),
            "benchmarks.csv"
        );
    }
    
    std::uint32_t seed = 12345;
    if (argc > 1) seed = static_cast<std::uint32_t>(std::stoul(argv[1]));

    const int SIZE = 320;  // 102,400 tiles
    Grid grid(SIZE, SIZE);
    CAParams params;       

    // Timing
    auto start = std::chrono::steady_clock::now();
    generateCellular(grid, params, seed);
    auto end = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();

    // Tile Type
    std::array<int, 6> counts{};
    for (TileType t : grid.tiles) counts[static_cast<int>(t)]++;

    std::cout << "Cellular Automata | " << SIZE << "x" << SIZE
              << " (" << grid.tiles.size() << " tiles) | seed " << seed << "\n"
              << "Generation time: " << ms << " ms\n"
              << "Empty " << counts[0] << ", Stone " << counts[1]
              << ", Moss " << counts[2] << ", Water " << counts[3]
              << ", Crystal " << counts[4] << ", Spike " << counts[5] << "\n";

    runViewer(grid);
    return 0;
}

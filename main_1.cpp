#include "CellularAutomata.h"
#include "Display.h"
#include "Grid.h"
#include "RandomWalk.h"
#include <array>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    
    std::uint32_t seed = 12345;
    if (argc > 1) seed = static_cast<std::uint32_t>(std::stoul(argv[1]));

    const int SIZE = 320;  // 102,400 tiles

    // Cellular Automata Algorithm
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

    // Random Walk Algorithm
    Grid grid2(SIZE, SIZE);
    RWParams rwparams;

    // Timing
    auto startRW = std::chrono::steady_clock::now();
    generateRandomWalk(grid2, rwparams, seed);
    auto endRW = std::chrono::steady_clock::now();
    double msRW = std::chrono::duration<double, std::milli>(endRW - startRW).count();

    // Metrics
    std::vector<int> tileCountRW(6);
    for (TileType t : grid2.tiles) { tileCountRW[static_cast<int>(t)]++; }

    std::cout << "\n" << "========== RANDOM WALK ==========" << "\n\n";
    std::cout << "Random Walk | " << SIZE << "x" << SIZE
              << " (" << grid.tiles.size() << " tiles) | seed " << seed << "\n"
              << "Generation time: " << msRW << " ms\n"
              << "Empty " << tileCountRW[0] << ", Stone " << tileCountRW[1]
              << ", Moss " << tileCountRW[2] << ", Water " << tileCountRW[3]
              << ", Crystal " << tileCountRW[4] << ", Spike " << tileCountRW[5] << "\n";

    runViewer(grid2);

    return 0;
}

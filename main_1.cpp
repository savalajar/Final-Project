/* Contributions by Saurav Savalajkar, Maddex Pure, and Moises Miranda Manzanedo */

#include "Benchmark.h"
#include "CellularAutomata.h"
#include "Display.h"
#include "Grid.h"
#include "RandomWalk.h"
#include "Scoring.h"
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>


int main(int argc, char* argv[]) {
    // Batch mode bypasses the interactive viewer/menu.
    if (argc > 1 && std::string(argv[1]) == "--batch") {
        return runBatchFromArgs(argc, argv);
    }

    std::cout << R"(
#     #     #     ######    #####   #######  #     #
##   ##    # #    #     #  #     #  #        ##    #
# # # #   #   #   #     #  #        #        # #   #
#  #  #  #     #  ######   #  ####  #####    #  #  #
#     #  #######  #        #     #  #        #   # #
#     #  #     #  #        #     #  #        #    ##
#     #  #     #  #         #####   #######  #     #
)";

    // Seed/Size for both algorithms
    std::uint32_t seed = 12345;
    if (argc > 1) seed = static_cast<std::uint32_t>(std::stoul(argv[1]));
    const int SIZE = 320;  // 102,400 tiles
    bool scoringEnabled = false;

    while (true) {
        // Get user input for algorithm specifics
        std::cout << "\n*Scoring only compatible with non-decorated maps"
            << "\nAlgorithm | 'c' for Cellular Automata, 'r' for Random Walk, 's' to toggle scoring*, 'q' for Quit --> ";
        std::string alg;
        std::getline(std::cin, alg);
        std::cout << '\n';
        if (alg == "r") {
            // Random Walk Algorithm
            Grid grid(SIZE, SIZE);
            Difficulty d;
            bool enableDecor, enableSmartWalk;
            std::cout << "==================== PARAMETERS ====================" << '\n';

            // Get user input for algorithm parameters
            while (true) {
                std::string difficulty, decor, smartWalk;

                std::cout << "Difficulty | 'e' for Easy, 'm' for Medium, 'h' for Hard --> ";
                std::getline(std::cin, difficulty);
                if (difficulty == "e") d = Difficulty::EASY;
                else if (difficulty == "m") d = Difficulty::MEDIUM;
                else if (difficulty == "h") d = Difficulty::HARD;
                else {
                    std::cout << "\nInvalid difficulty provided, please try again.\n";
                    continue;
                }

                std::cout << "Enable map decor | 'y' for Yes, 'n' for No --> ";
                std::getline(std::cin, decor);
                if (decor == "y") enableDecor = true;
                else if (decor == "n") enableDecor = false;
                else {
                    std::cout << "\nInvalid decor option provided, please try again.\n";
                    continue;
                }

                std::cout << "Enable smart walk heuristic | 'y' for Yes, 'n' for No --> ";
                std::getline(std::cin, smartWalk);
                if (smartWalk == "y") enableSmartWalk = true;
                else if (smartWalk == "n") enableSmartWalk = false;
                else {
                    std::cout << "\nInvalid smart walk option provided, please try again.\n";
                    continue;
                }

                std::cout << '\n';
                break;
            }

            RWParams rwparams(d);
            rwparams.addDecor = enableDecor;
            rwparams.favorUndiscovered = enableSmartWalk;

            // Timing
            auto startRW = std::chrono::steady_clock::now();
            generateRandomWalk(grid, rwparams, seed);
            auto endRW = std::chrono::steady_clock::now();
            double msRW = std::chrono::duration<double, std::milli>(endRW - startRW).count();

            // Metrics
            std::vector<int> tileCountRW(6);
            for (TileType t: grid.tiles) { tileCountRW[static_cast<int>(t)]++; }

            std::cout << "==================== RANDOM WALK ===================" << '\n';
            std::cout << SIZE << "x" << SIZE << " (" << grid.tiles.size() << " tiles) | seed " << seed << "\n"
                    << "Generation time: " << msRW << " ms\n"
                    << "Empty " << tileCountRW[0] << " (" << static_cast<double>(tileCountRW[0]) / grid.tiles.size() * 100
                    << "%), "
                    << "Stone " << tileCountRW[1] << " (" << static_cast<double>(tileCountRW[1]) / grid.tiles.size() * 100
                    << "%), "
                    << "Moss " << tileCountRW[2] << " (" << static_cast<double>(tileCountRW[2]) / grid.tiles.size() * 100
                    << "%), "
                    << "Water " << tileCountRW[3] << " (" << static_cast<double>(tileCountRW[3]) / grid.tiles.size() * 100
                    << "%), "
                    << "Crystal " << tileCountRW[4] << " (" << static_cast<double>(tileCountRW[4]) / grid.tiles.size() *
                    100 << "%), "
                    << "Spike " << tileCountRW[5] << " (" << static_cast<double>(tileCountRW[5]) / grid.tiles.size() * 100
                    << "%), " << '\n';

            if (scoringEnabled && !enableDecor) {
                auto scores = score(grid);
                std::cout << "====================== SCORING =====================" << '\n';
                std::cout << "Connectedness: " << scores[Metric::CONNECTEDNESS] * 100 << "%" << '\n';
                std::cout << "Completeness: " << scores[Metric::COMPLETENESS] * 100 << "%" << '\n';
                std::cout << "Overall: " << scores[Metric::OVERALL] * 100 << "%" << '\n';
            }

            runViewer(grid);
        }
        else if (alg == "c") {
            // Cellular Automata Algorithm
            Grid grid(SIZE, SIZE);
            char caDifficulty;
            bool caDecor;
            std::cout << "==================== PARAMETERS ====================" << '\n';

            // Get user input for algorithm parameters
            while (true) {
                std::string difficulty, decor;

                std::cout << "Difficulty | 'e' for Easy, 'm' for Medium, 'h' for Hard --> ";
                std::getline(std::cin, difficulty);
                if (difficulty == "e" || difficulty == "m" || difficulty == "h") caDifficulty = difficulty[0];
                else {
                    std::cout << "\nInvalid difficulty provided, please try again.\n";
                    continue;
                }

                std::cout << "Enable map decor | 'y' for Yes, 'n' for No --> ";
                std::getline(std::cin, decor);
                if (decor == "y") caDecor = true;
                else if (decor == "n") caDecor = false;
                else {
                    std::cout << "\nInvalid decor option provided, please try again.\n";
                    continue;
                }

                std::cout << '\n';
                break;
            }

            CAParams params = makeCAParams(caDifficulty, caDecor);

            // Timing
            auto start = std::chrono::steady_clock::now();
            generateCellular(grid, params, seed);
            auto end = std::chrono::steady_clock::now();
            double ms = std::chrono::duration<double, std::milli>(end - start).count();

            // Tile Type
            std::array<int, 6> counts{};
            for (TileType t: grid.tiles) counts[static_cast<int>(t)]++;

            std::cout << "================= CELLULAR AUTOMATA ================" << '\n';
            std::cout << SIZE << "x" << SIZE << " (" << grid.tiles.size() << " tiles) | seed " << seed << "\n"
                    << "Generation time: " << ms << " ms\n"
                    << "Empty " << counts[0] << " (" << static_cast<double>(counts[0]) / grid.tiles.size() * 100 << "%), "
                    << "Stone " << counts[1] << " (" << static_cast<double>(counts[1]) / grid.tiles.size() * 100 << "%), "
                    << "Moss " << counts[2] << " (" << static_cast<double>(counts[2]) / grid.tiles.size() * 100 << "%), "
                    << "Water " << counts[3] << " (" << static_cast<double>(counts[3]) / grid.tiles.size() * 100 << "%), "
                    << "Crystal " << counts[4] << " (" << static_cast<double>(counts[4]) / grid.tiles.size() * 100 << "%), "
                    << "Spike " << counts[5] << " (" << static_cast<double>(counts[5]) / grid.tiles.size() * 100 << "%), "
                    << '\n';

            if (scoringEnabled && !caDecor) {
                auto scores = score(grid);
                std::cout << "====================== SCORING =====================" << '\n';
                std::cout << "Connectedness: " << scores[Metric::CONNECTEDNESS] * 100 << "%" << '\n';
                std::cout << "Completeness: " << scores[Metric::COMPLETENESS] * 100 << "%" << '\n';
                std::cout << "Overall: " << scores[Metric::OVERALL] * 100 << "%" << '\n';
            }

            runViewer(grid);
        }
        else if (alg == "s") {
            scoringEnabled = !scoringEnabled;
            std::cout << "SCORING: " << (scoringEnabled ? "ENABLED" : "DISABLED") << '\n';
        }
        else if (alg == "q") break;
        else std::cout << "Invalid choice, please try again.\n";
    }

    return 0;
}

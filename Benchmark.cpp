/* Moises Miranda Manzanedo — MapGen automated benchmarking.
 * C++14, standard library only.
 * Benchmarks two generators, exports tile statistics and raw-map scores.
 */
#include "Benchmark.h"

#include "CellularAutomata.h"
#include "Grid.h"
#include "RandomWalk.h"
#include "Scoring.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

enum class Generator { Cellular, RandomWalk, Both };

struct Options {
    Generator generator = Generator::Both;
    int runs = 5;
    int mapSize = 320;
    std::uint32_t firstSeed = 12345;
    char difficulty = 'm';
    bool decor = false;    // Raw maps so Maddex's scorer can evaluate them.
    bool smartWalk = true; // RandomWalk only, favor undiscovered areas.
    bool calculateScores = true;
    std::string csvPath = "benchmarks.csv";
};

struct Stats {
    int runs = 0;
    double totalMs = 0.0;
    double minimumMs = std::numeric_limits<double>::max();
    double maximumMs = 0.0;
    double overallTotal = 0.0;
    int scoredRuns = 0;

    void add(double elapsed, bool scored, double overall) {
        ++runs;
        totalMs += elapsed;
        minimumMs = std::min(minimumMs, elapsed);
        maximumMs = std::max(maximumMs, elapsed);
        if (scored) {
            overallTotal += overall;
            ++scoredRuns;
        }
    }
};

std::array<std::size_t, 6> countTiles(const Grid& grid) {
    // Grid.h defines Empty, Stone, Moss, Water, Crystal, Spike in this order.
    std::array<std::size_t, 6> counts{};
    for (TileType type : grid.tiles) {
        const std::size_t index = static_cast<std::size_t>(type);
        if (index < counts.size()) ++counts[index];
    }
    return counts;
}

bool parsePositiveInt(const std::string& input, int& output) {
    if (input.empty() || !std::all_of(input.begin(), input.end(),
        [](char c) { return c >= '0' && c <= '9'; })) return false;
    try {
        const unsigned long long number = std::stoull(input);
        if (number == 0 || number > static_cast<unsigned long long>(std::numeric_limits<int>::max())) return false;
        output = static_cast<int>(number);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseSeed(const std::string& input, std::uint32_t& output) {
    if (input.empty() || !std::all_of(input.begin(), input.end(),
        [](char c) { return c >= '0' && c <= '9'; })) return false;
    try {
        const unsigned long long number = std::stoull(input);
        if (number > std::numeric_limits<std::uint32_t>::max()) return false;
        output = static_cast<std::uint32_t>(number);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseOnOff(const std::string& value, bool& enabled) {
    if (value == "on") { enabled = true; return true; }
    if (value == "off") { enabled = false; return true; }
    return false;
}

void usage() {
    std::cerr
        << "Usage: ./mapgen --batch [both|cellular|randomwalk] RUNS SIZE SEED "
           "[--difficulty e|m|h] [--decor on|off] [--smart on|off] "
           "[--score on|off] [--csv PATH]\n"
        << "Example: ./mapgen --batch both 5 320 12345 --decor off --csv benchmarks.csv\n"
        << "Old format --batch 5 320 12345 is supported (Cellular Automata only).\n";
}

const char* generatorName(Generator generator) {
    return generator == Generator::Cellular ? "CellularAutomata" : "RandomWalk";
}

Difficulty rwDifficulty(char d) {
    return d == 'e' ? Difficulty::EASY : d == 'h' ? Difficulty::HARD : Difficulty::MEDIUM;
}

void printStats(const char* name, const Stats& stats) {
    if (!stats.runs) return;
    std::cout << name << ": " << stats.runs << " runs, mean "
              << (stats.totalMs / stats.runs) << " ms, min "
              << stats.minimumMs << " ms, max " << stats.maximumMs << " ms";
    if (stats.scoredRuns) {
        std::cout << ", mean overall score "
                  << (stats.overallTotal / stats.scoredRuns);
    }
    std::cout << '\n';
}

int runBatch(const Options& opts) {
    if (opts.runs < 1 || opts.runs > 1000 || opts.mapSize < 16 || opts.mapSize > 1024 ||
        opts.firstSeed > std::numeric_limits<std::uint32_t>::max() - static_cast<std::uint32_t>(opts.runs - 1)) {
        std::cerr << "Invalid batch settings: runs 1..1000, size 16..1024, non-overflowing seeds required.\n";
        return 1;
    }
    std::ofstream csv(opts.csvPath.c_str(), std::ios::trunc);
    if (!csv) {
        std::cerr << "Unable to open CSV file: " << opts.csvPath << '\n';
        return 1;
    }

    csv << "algorithm,run,seed,width,height,total_tiles,difficulty,decor,smart_walk,"
           "generation_ms,empty,stone,moss,water,crystal,spike,"
           "connectedness_score,completeness_score,overall_score,scoring_ms\n";
    csv << std::fixed << std::setprecision(6);

    Stats caStats, rwStats;
    const bool doCA = opts.generator == Generator::Both || opts.generator == Generator::Cellular;
    const bool doRW = opts.generator == Generator::Both || opts.generator == Generator::RandomWalk;
    const bool canScore = opts.calculateScores && !opts.decor;
    if (opts.calculateScores && opts.decor) {
        std::cout << "Note: scoring disabled with decor on; scorer supports raw maps only.\n";
    }

    for (int run = 1; run <= opts.runs; ++run) {
        const std::uint32_t seed = opts.firstSeed + static_cast<std::uint32_t>(run - 1);
        for (int algorithm = 0; algorithm < 2; ++algorithm) {
            const bool cellular = algorithm == 0;
            if ((cellular && !doCA) || (!cellular && !doRW)) continue;

            Grid grid(opts.mapSize, opts.mapSize); // Allocate outside timing.
            const auto start = std::chrono::steady_clock::now();
            if (cellular) {
                const CAParams params = makeCAParams(opts.difficulty, opts.decor);
                generateCellular(grid, params, seed);
            } else {
                RWParams params(rwDifficulty(opts.difficulty));
                params.addDecor = opts.decor;
                params.favorUndiscovered = opts.smartWalk;
                generateRandomWalk(grid, params, seed);
            }
            const auto finish = std::chrono::steady_clock::now();
            const double generationMs = std::chrono::duration<double, std::milli>(finish - start).count();

            const auto counts = countTiles(grid);
            std::vector<double> scores;
            double scoringMs = 0.0;
            if (canScore) {
                const auto scoringStart = std::chrono::steady_clock::now();
                scores = score(grid);
                const auto scoringFinish = std::chrono::steady_clock::now();
                scoringMs = std::chrono::duration<double, std::milli>(scoringFinish - scoringStart).count();
                if (scores.size() <= static_cast<std::size_t>(Metric::OVERALL)) {
                    std::cerr << "Scoring returned too few results.\n";
                    return 1;
                }
            }

            csv << generatorName(cellular ? Generator::Cellular : Generator::RandomWalk)
                << ',' << run << ',' << seed << ',' << grid.width << ',' << grid.height
                << ',' << grid.tiles.size() << ',' << opts.difficulty << ','
                << (opts.decor ? "on" : "off") << ',';
            if (!cellular) csv << (opts.smartWalk ? "on" : "off");
            csv << ',' << generationMs;
            for (std::size_t count : counts) csv << ',' << count;
            if (canScore) {
                csv << ',' << scores[Metric::CONNECTEDNESS]
                    << ',' << scores[Metric::COMPLETENESS]
                    << ',' << scores[Metric::OVERALL]
                    << ',' << scoringMs;
            } else {
                csv << ",,,,"; // Four unavailable scoring columns.
            }
            csv << '\n';
            if (!csv) {
                std::cerr << "Unable to write CSV file: " << opts.csvPath << '\n';
                return 1;
            }

            Stats& stats = cellular ? caStats : rwStats;
            stats.add(generationMs, canScore, canScore ? scores[Metric::OVERALL] : 0.0);
        }
    }

    csv.close();
    if (!csv) {
        std::cerr << "Unable to finish writing CSV file: " << opts.csvPath << '\n';
        return 1;
    }
    std::cout << std::fixed << std::setprecision(3)
              << "Batch complete: " << opts.runs << " run(s) per algorithm at "
              << opts.mapSize << 'x' << opts.mapSize << ".\n";
    printStats("Cellular Automata", caStats);
    printStats("Random Walk", rwStats);
    std::cout << "CSV saved: " << opts.csvPath << '\n'
              << "Scores in CSV are fractions from 0 to 1; scoring time excluded from generation time.\n";
    return 0;
}

} // namespace

int runBatchFromArgs(int argc, char* argv[]) {
    Options opts;
    if (argc < 5) { usage(); return 1; }
    int valuesStart = 2;
    const std::string first = argv[2];
    if (first == "both") { opts.generator = Generator::Both; valuesStart = 3; }
    else if (first == "cellular" || first == "ca") { opts.generator = Generator::Cellular; valuesStart = 3; }
    else if (first == "randomwalk" || first == "rw") { opts.generator = Generator::RandomWalk; valuesStart = 3; }
    else { opts.generator = Generator::Cellular; } // Old CLI format.

    if (argc < valuesStart + 3 ||
        !parsePositiveInt(argv[valuesStart], opts.runs) ||
        !parsePositiveInt(argv[valuesStart + 1], opts.mapSize) ||
        !parseSeed(argv[valuesStart + 2], opts.firstSeed)) {
        usage(); return 1;
    }
    for (int i = valuesStart + 3; i < argc; i += 2) {
        if (i + 1 >= argc) { usage(); return 1; }
        const std::string flag = argv[i];
        const std::string value = argv[i + 1];
        if (flag == "--difficulty") {
            if (value != "e" && value != "m" && value != "h") { usage(); return 1; }
            opts.difficulty = value[0];
        } else if (flag == "--decor") {
            if (!parseOnOff(value, opts.decor)) { usage(); return 1; }
        } else if (flag == "--smart") {
            if (!parseOnOff(value, opts.smartWalk)) { usage(); return 1; }
        } else if (flag == "--score") {
            if (!parseOnOff(value, opts.calculateScores)) { usage(); return 1; }
        } else if (flag == "--csv") {
            if (value.empty()) { usage(); return 1; }
            opts.csvPath = value;
        } else {
            usage(); return 1;
        }
    }
    return runBatch(opts);
}

int runCellularBatch(int runs, int mapSize, std::uint32_t firstSeed,
                     const std::string& csvPath) {
    Options opts;
    opts.generator = Generator::Cellular;
    opts.runs = runs;
    opts.mapSize = mapSize;
    opts.firstSeed = firstSeed;
    opts.csvPath = csvPath;
    opts.decor = true; // Keep the earlier Cellular Automata batch settings.
    return runBatch(opts);
}

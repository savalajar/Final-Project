/*
Maddex Pure
Random Walk Pathfinding Algorithm
*/

#include <set>
#include <stack>
#include <random>
#include <vector>
#include "Grid.h"
#include "RandomWalk.h"

// Validate if a step is possible or not
bool canStep(const int x, const int y, const std::set<std::pair<int, int>>& touched, const Grid& grid) {
    return grid.inBounds(x, y) && !touched.count(std::pair<int, int>(x, y));
}

void generateRandomWalk(Grid& grid, const RWParams params, std::uint32_t seed) {

    std::mt19937 random(seed);

    /* Algorithm steps */
    /*

    1. Start in the middle of the map.
    2. Step in a random cardinal direction.
    3. Add the step to the touched positions.
    4. Calculate valid possible steps and put them in a vector
        A valid step: a) Has not been touched before. b) Is not a border (out of bounds)
    5. Randomly generate a number within the vector index range to choose a step
    6. Repeat until the fill percentage is met

    */

    // Initialize starting spot in the middle
    int x = grid.width / 2;
    int y = grid.height / 2;
    grid.at(x, y) = TileType::Empty;

    std::set<std::pair<int, int>> touched; // Which tiles the walk has already been to
    //std::set<std::pair<int, int>> complete; // Which tiles have all four directions already walked
    std::stack<std::pair<int, int>> path; // Keeps track of previous steps for backtracking
    touched.emplace(x, y);
    path.emplace(x, y);

    double currentFill = touched.size() / (static_cast<double>(grid.width) * grid.height);

    // Assumes current step has already been documented in touched and path
    while (currentFill < params.fillPercent) {
        // List of valid directions to move in: pair<x, y>
        std::vector<std::pair<int, int>> validSteps;
        if (canStep(x + 1, y, touched, grid)) { validSteps.emplace_back(x + 1, y); } // Right
        if (canStep(x - 1, y, touched, grid)) { validSteps.emplace_back(x - 1, y); } // Left
        if (canStep(x, y - 1, touched, grid)) { validSteps.emplace_back(x, y - 1); } // Up
        if (canStep(x, y + 1, touched, grid)) { validSteps.emplace_back(x, y + 1); } // Down

        if (validSteps.empty()) { // Stuck, no valid steps to make
            path.pop(); // Go back one step
            x = path.top().first;
            y = path.top().second;
            continue;
        }
        // Determine the next step randomly
        std::uniform_int_distribution<> range(0, validSteps.size() - 1);
        std::pair<int, int> nextPosition = validSteps[range(random)];
        x = nextPosition.first;
        y = nextPosition.second;
        grid.at(x, y) = TileType::Empty;
        touched.emplace(x, y);
        path.emplace(x, y);

        // Update fill percentage
        currentFill = touched.size() / (static_cast<double>(grid.width) * grid.height);
    }

}
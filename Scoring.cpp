/* Maddex Pure
 * Heuristic Scoring Algorithm
 * for Procedurally Generated Grids
 * (Compatible only with non-decorated grids) */

#include "Grid.h"
#include "GridOps.h"
#include "Scoring.h"
#include <set>
#include <utility>
#include <vector>

/* ========== Helpers ========== */

// Returns true if chunk (starting at (startX, startY)) has been touched by a generation algorithm
bool checkChunk(const int startX, const int startY, const int chunkSize, const std::set<std::pair<int, int>>& touched, const Grid& grid) {
    for (int y = startY; y < startY + chunkSize; ++y) {
        for (int x = startX; x < startX + chunkSize; ++x) {
            if (touched.count(std::pair<int, int>(x, y))) {
                return true;
            }
        }
    }
    return false;
}

/* Recursively fills a single-tile empty room (set), expanding to stone borders;
 * Places each empty tile found in room (local) and touched (global) sets. */
void expandRoom(std::pair<int, int> currPos,
                std::set<std::pair<int, int>>& room,
                std::set<std::pair<int, int>>& touched,
                const Grid& grid) {

    touched.insert(currPos);
    room.insert(currPos);

    for (std::pair<int, int> emptyNeighbor : getTouching(currPos.first, currPos.second, TileType::Empty, grid)) {
        if (touched.count(emptyNeighbor) == 0) { // Only recursively fill if the neighbor has not been touched yet
            expandRoom(emptyNeighbor, room, touched, grid);
        }
    }
}

/* ========== Scoring Algorithm Overview ==========
 * Connectedness: If placed on an arbitrary empty tile, what's the chance it's connected to the rest of
 * the cave system? Catalogues rooms and uses the largest one to assess connectedness.
 * Completeness: How many chunks are carved through? Does generation reach the far edges
 * of the cave? Clustered rooms earn a low score.
 * Overall: Computed based on the connectedness and completeness of the given grid.
 * !! Only works for maps without decor - Solely identifies empty or stone tiles. */
std::vector<double> score(const Grid& grid) {
    std::vector<double> scores;
    std::set<std::pair<int, int>> touched;

    // Connectedness
    std::vector<std::set<std::pair<int, int>>> rooms;
    // Get all connected components (rooms)
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            if (grid.at(x, y) == TileType::Empty && touched.count(std::pair<int, int>(x, y)) == 0) {
                std::set<std::pair<int, int>> room;
                expandRoom(std::pair<int, int>(x, y), room, touched, grid);
                rooms.push_back(room);
            }
        }
    }
    int biggestRoomSize = 0;
    int totalEmptySpaces = 0;
    for (auto it = rooms.begin(); it != rooms.end(); ++it) {
        totalEmptySpaces += it->size();
        biggestRoomSize = it->size() > biggestRoomSize ? it->size() : biggestRoomSize;
    }
    if (totalEmptySpaces == 0) scores.push_back(0.0);
    else scores.push_back(static_cast<double>(biggestRoomSize) / totalEmptySpaces);

    // Completeness
    // Step chunk by chunk (16 x 16) to determine if the chunk has been hit by the generation algorithm.
    int chunkSize = 16;
    int lastChunkY = (grid.height / chunkSize) * chunkSize - chunkSize; // Only full chunks included
    int lastChunkX = (grid.width / chunkSize) * chunkSize - chunkSize;  // Top leftmost tile of bottom rightmost chunk
    int totalChunks = (grid.height / chunkSize) * (grid.width / chunkSize);
    int chunksTouched = 0;

    for (int chunkY = 0; chunkY <= lastChunkY; chunkY += chunkSize) {
        for (int chunkX = 0; chunkX <= lastChunkX; chunkX += chunkSize) {
            chunksTouched += checkChunk(chunkX, chunkY, chunkSize, touched, grid);
        }
    }
    if (totalChunks == 0) scores.push_back(0.0);
    else scores.push_back(static_cast<double>(chunksTouched) / totalChunks);

    double scoreSum = 0;
    for (double score : scores) {
        scoreSum += score;
    }
    scores.push_back(scoreSum / scores.size());

    return scores;
}
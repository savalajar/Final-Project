// Saurav's console visuals: chunk display + WASD viewer.
// Display.cpp
#include "Display.h"
#include <algorithm>
#include <iostream>
#include <string>

char symbolFor(TileType t) {
    switch (t) {
        case TileType::Stone:   return '#';
        case TileType::Empty:   return '.';
        case TileType::Moss:    return '"';
        case TileType::Water:   return '~';
        case TileType::Crystal: return '$';
        case TileType::Spike:   return '^';
    }
    return '?';
}

void displayChunk(const Grid& g, int startX, int startY, int w, int h) {
    // Build the whole picture in one string, then print once.
    // Printing one character at a time is much slower.
    std::string out;
    out.reserve(static_cast<std::size_t>(w + 1) * h);
    for (int y = startY; y < startY + h && y < g.height; ++y) {
        for (int x = startX; x < startX + w && x < g.width; ++x) {
            out += symbolFor(g.at(x, y));
        }
        out += '\n';
    }
    std::cout << out;
}

void runViewer(const Grid& g, int chunkW, int chunkH) {
    chunkW = std::min(chunkW, g.width);
    chunkH = std::min(chunkH, g.height);
    // Modified to start at the middle chunk of the grid
    int camX = (g.width / 2) - (chunkW / 2);
    int camY = (g.height / 2) - (chunkH / 2);   // top-left corner of the visible chunk
    int stepX = chunkW / 2;                     // move half a screen per keypress
    int stepY = chunkH / 2;

    while (true) {
        std::cout << "\nViewing x " << camX << "-" << camX + chunkW - 1
                  << ", y " << camY << "-" << camY + chunkH - 1
                  << " of " << g.width << "x" << g.height << "\n";
        displayChunk(g, camX, camY, chunkW, chunkH);
        std::cout << "Legend: # stone  . empty  \" moss  ~ water  $ crystal  ^ spike\n"
                  << "Move with w/a/s/d, quit with q (then press Enter): ";

        std::string input;
        if (!std::getline(std::cin, input)) break;  // input closed
        if (input.empty()) continue;

        switch (input[0]) {
            case 'w': camY -= stepY; break;
            case 's': camY += stepY; break;
            case 'a': camX -= stepX; break;
            case 'd': camX += stepX; break;
            case 'q': return;
            default:  std::cout << "Unknown command.\n"; break;
        }
        // Keep the camera inside the map.
        camX = std::max(0, std::min(camX, g.width - chunkW));
        camY = std::max(0, std::min(camY, g.height - chunkH));
    }
}

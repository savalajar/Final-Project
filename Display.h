// Saurav's console visuals: chunk display + WASD viewer.
#pragma once
#include "Grid.h"

char symbolFor(TileType t);

// w x h window
void displayChunk(const Grid& g, int startX, int startY, int w, int h);

// Interactive Loop
void runViewer(const Grid& g, int chunkW = 60, int chunkH = 25);

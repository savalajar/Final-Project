MapGen: Cellular Automata & Console Display

Author: Saurav Savalajkar (@savalajar)

Cellular Automata: a seeded cave-map generation algorithm
Chunk viewer: pan around the 320 x 320 map with W/A/S/D

Files & Purpose

CellularAutomata.h	CAParams settings struct and function declarations
CellularAutomata.cpp	The generation algorithm and difficulty presets
Display.h	Display function declarations
Display.cpp	Tile symbols, chunk printing, and the interactive viewer
Grid.h	Shared map structure (tile storage, bounds checking, tile access)

Build & Run

Requires a C++14 compiler (the course standard). No external libraries.


g++ -std=c++14 -O2 -Wall *.cpp -o mapgen
./mapgen 42


42 is the seed. The same seed always produces the same map. Leave it out to use the default seed (12345).
-O2 turns on compiler optimizations, so the generation times are fair to compare.

Using Cellular Automata from the menu
Algorithm | 'c' for Cellular Automata, 'r' for Random Walk --> c
Difficulty | 'e' for Easy, 'm' for Medium, 'h' for Hard --> h
Enable map decor | 'y' for Yes, 'n' for No --> y

The program then prints the map size, seed, generation time, and the count and percentage of each tile type, and opens the chunk viewer.




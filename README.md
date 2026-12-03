# Build & Run 
**Authors:** 
Saurav Savalajkar ([@savalajar](https://github.com/savalajar)),
Maddex Pure ([@M-Pure](https://github.com/M-Pure))

Requires a C++14 compiler (the course standard). No external libraries.

```bash
g++ -std=c++14 -O2 -Wall *.cpp -o mapgen
./mapgen 42
```

- `42` is the **seed**. The same seed always produces the same map. Leave it out to use the default seed (`12345`).
- `-O2` turns on compiler optimizations, so the generation times are fair to compare.

## Configuring Generation Algorithms

```
Algorithm | 'c' for Cellular Automata, 'r' for Random Walk, 's' to toggle scoring -->
Difficulty | 'e' for Easy, 'm' for Medium, 'h' for Hard -->
Enable map decor | 'y' for Yes, 'n' for No -->
Enable smart walk heuristic | 'y' for Yes, 'n' for No --> (Random Walk Only)
```

For each setting, type the desired option then ENTER. Toggle scoring enables connectivity and completeness metric calculations for the generated map until turned off - only compatible with non-decorated maps ('n' to decor). RandomWalk has an additional setting, called SmartWalk, that increases map completeness by favoring paths toward undiscovered map regions (the resulting map is also more geometric). The program then prints map size, seed, generation time, the count and percentage of each tile type, scoring (if toggled ON), and opens the chunk viewer.

---

## Using the Chunk Viewer
<img width="488" height="621" alt="Screenshot 2026-12-02 at 3 24 45 PM" src="https://github.com/user-attachments/assets/9fb8a711-44e5-43e7-a61f-aff9324f217a" />

After entering settings and parameters, the middle 60 x 24 tile chunk of the procedurally generated map will be displayed. Current x and y coordinates, as well as grid size, are visible at the top of the chunk view. A legend is located below it that provides tile types including empty space, stone, moss, water, crystal, or spikes. The letters w a s d are used to pan the grid by half-chunk and correspond to the four cardinal directions. 
**W**: Up
**A**: Left
**S**: Down
**D**: Right
**Q**: Exit the chunk viewer and return to the main menu.

# Functionality Walkthrough

## Cellular Automata & Console Display

**Author:** Saurav Savalajkar ([@savalajar](https://github.com/savalajar))

This section of MapGen covers:
- **Cellular Automata**: a seeded cave-map generation algorithm
- **Difficulty & decor settings** for Cellular Automata
- **Console display**: tile symbols and chunk printing
- **Chunk viewer**: pan around the 320 x 320 map with W/A/S/D

---

## Files

| File | Purpose |
|---|---|
| `CellularAutomata.h` | `CAParams` settings struct and function declarations |
| `CellularAutomata.cpp` | The generation algorithm and difficulty presets |
| `Display.h` | Display function declarations |
| `Display.cpp` | Tile symbols, chunk printing, and the interactive viewer |
| `Grid.h` | Shared map structure (tile storage, bounds checking, tile access) |

---



## How Cellular Automata Works

The algorithm turns random noise into natural-looking caves in three steps.

**1. Random fill.** Each tile becomes Stone with probability `fillPercent`; otherwise it is Empty. Border tiles are always Stone, so the map is enclosed.

**2. Smoothing.** The grid is smoothed over `smoothingPasses` passes (default 5). For each tile, count how many of its 8 neighbors are Stone (tiles outside the map count as Stone):

| Stone neighbors | Result |
|---|---|
| 5 or more (`>= wallThreshold`) | becomes Stone |
| exactly 4 | keeps its current type |
| 3 or fewer | becomes Empty |

Each pass writes its results into a **second buffer grid**, and then the two grids swap (`std::swap`, O(1)). Without the buffer, tiles already updated in a pass would affect neighbors still being checked, which would skew the map.

**3. Decoration (optional).** If decor is on, each Empty tile rolls once:
- **Crystal** (`$`): reward, `crystalChance`
- **Water** (`~`): `waterChance`
- **Spike** (`^`): hazard, `spikeChance`
- **Moss** (`"`): grows on Empty tiles that touch 3 or more Stone tiles (along cave walls)

If decor is off, the function stops after smoothing, leaving only Stone and Empty. Scoring uses maps without decor, so it measures the cave structure itself.

**Seeding.** The algorithm creates its own `std::mt19937` from the seed. Because it doesn't share a random number generator with Random Walk, changes to one algorithm never change the other's maps.

**Known characteristic.** Cellular Automata does **not** guarantee connectivity. It can leave isolated caves the player can't reach, which the connectedness score is designed to detect. Random Walk, by contrast, always produces connected paths.

---

## Settings & Difficulty

All tuning values live in the `CAParams` struct. `makeCAParams(difficulty, decor)` builds them from the menu answers:

| Setting | Easy (`e`) | Medium (`m`) | Hard (`h`) |
|---|---|---|---|
| `fillPercent` (starting stone chance) | 0.42 | 0.45 | 0.48 |
| `spikeChance` (hazards) | 0.005 | 0.01 | 0.03 |
| `crystalChance` (rewards) | 0.015 | 0.01 | 0.005 |
| `waterChance` | 0.02 | 0.02 | 0.02 |
| `smoothingPasses` | 5 | 5 | 5 |
| `wallThreshold` | 5 | 5 | 5 |

Results with seed 42 and decor on:

| | Stone tiles | Spikes | Crystals |
|---|---|---|---|
| Easy | 21,212 | 396 | 1,201 |
| Medium | 31,699 | 701 | 699 |
| Hard | 44,339 | 1,773 | 288 |

Harder maps have tighter caves, about 3x more spikes than Medium, and fewer crystals.

---

## Console Display & Chunk Viewer

At 320 x 320, the full map (102,400 tiles) is too large for a console, so the viewer shows one chunk at a time (60 x 24 by default).

### Tile symbols

| Symbol | Tile |
|---|---|
| `#` | Stone |
| `.` | Empty |
| `"` | Moss |
| `~` | Water |
| `$` | Crystal |
| `^` | Spike |

### Controls

Type a key and press **Enter**:

| Key | Action |
|---|---|
| `w` | Move up |
| `a` | Move left |
| `s` | Move down |
| `d` | Move right |
| `q` | Leave the viewer and return to the algorithm menu |

Each move shifts the view by half a chunk. The camera is kept inside the map with `std::max`/`std::min`. (This replaced C++17's `std::clamp` to stay C++14-compatible.) Each chunk is built into one string and printed with a single call, which is much faster than printing one character at a time.

To exit the program completely, press **Ctrl+C** at the menu.

---

## Complexity

**n** = total tiles (`width * height`), **k** = smoothing passes (constant, 5), **w x h** = chunk size

| Function | Time | Notes |
|---|---|---|
| `countStoneNeighbors` | O(1) | Fixed 3 x 3 check |
| `isBorder` | O(1) | |
| `generateCellular` | **O(n)** | Fill O(n) + k passes O(kn) + decor O(n); k is constant. Space O(n) for the buffer grid |
| `makeCAParams` | O(1) | |
| `symbolFor` | O(1) | |
| `displayChunk` | O(w·h) | Independent of total map size |
| `runViewer` | O(w·h) per move | |

On a 320 x 320 map, generation takes about **20 ms** with `-O2`.


## Random Walk, Scoring, and GridOps

**Author:** Maddex Pure ([@M-Pure](https://github.com/M-Pure))

This section of MapGen covers:
- **Random Walk**: A seeded procedural generation algorithm
- **Difficulty & decor settings** for Random Walk
- **SmartWalk Heuristic** to improve Random Walk map completeness
- **Scoring Algorithms** used for map analysis
- **Grid Operations** useful to generation/scoring procedures

---

## Files 

| File | Purpose |
|---|---|
|`RandomWalk.h`| `Difficulty` enum class, `RWParams` struct, declaration |
|`RandomWalk.cpp`| Random walk and helper function implementations |
|`Scoring.h`| `Metric` namespace for scoring categories, scoring declaration |
|`Scoring.cpp`| Scoring algorithm implementation with helpers |
|`GridOps.h`| Declarations of useful grid (`Grid.h`) procedures |
|`GridOps.cpp`| `GridOps.h` implementations |

---


## How Random Walk Works

Random Walk takes a series of random steps to simulate arbitrary travel and carve a natural path in terrain.

### Procedure

**1. Prep and initialize.** Start in the middle of the map. Use a set of x, y coordinates to track locations that have already been walked. Use a stack to store the current path in case backtracking is required. 

**2. Begin the walk.** List potential steps up, left, down, or right. A valid step is both **in-bounds** and **not already walked**.

**3. Take a step.** Randomly choose 1 valid step and move in that direction. Change tile type to empty, mark the position as walked, update the path, and update fill percentage (total tiles / walked tiles). If no valid steps exist, **go back** a step (stack 'pop') and try again. 

**4. Keep walking.** (Repeat step 3) Until the fill percentage matches that of the RWParams struct.

**Note**: SmartWalk causes steps with lesser neighboring stones to be removed, leaving only those with the highest amount of stone neighbors. This operation happens a majority (but not all) the time to avoid unnatural map patterns. Additionally, decor is added after RandomWalk has finished if the 'decorEnabled' parameter is set to true. 

#### Decoration (optional)

Performs an additional pass over the grid to change tiles to moss, water, crystal, or spikes. Uses GridOps.h functions to determine criteria for tile material changes.

| Material | Criteria |
|---|---|
|Crystal| 4+ neighboring stones |
|Water| 3+ neighboring stones, 1 neighboring empty space |
|Moss| 1+ neighboring water source (radius 2), touching stone |
|Spike| |

**Note** Criteria listed are in addition to an RNG hit

**RNG Hit Scheme** (RN = Random Number)
- **Crystal**: 0 <= RN < crystalRange
- **Water**: crystalRange <= RN < waterRange
- **Moss**: waterRange <= RN < mossRange
- **Spike**: mossRange <= RN < spikeRange
**Rarity: Crystal > Water > Moss > Spike** (Generalized; depends on difficulty)

If decor is disabled only the walk portion of the algorithm will execute to allow scoring to analyze cave structure without bias.

**Seeding**: SmartWalk and decor use a separate seeded mt19937 generator so as not to interfere with random cave generation itself between trials.

**Guaranteed Connectedness:** Due to the nature of random walk, each step is accessible to the next and vice versa. This comes at the cost of below average completeness, mitigated with the SmartWalk heuristic.


### Settings & Difficulty

Parameters are passed as a RWParams struct, intialized with RWParams(Difficulty).

|Setting | Easy ('e') | Medium ('m') | Hard ('h') |
|---|---|---|---|
|`fillPercent`| 0.5 | 0.3 | 0.15 |
|`crystalRange`| 0.04 | 0.02 | 0.01 |
|`waterRange`| 0.11 | 0.09 | 0.08 |
|`mossRange` | 0.35 | 0.33 | 0.32 |
|`spikeRange` | 0.36 | 0.35 | 0.36 |

Harder maps result in less open spaces, less crystals, and more spikes.

## How Scoring Works

Scoring has two separate mechanisms. 

### Connectedness

Finds an empty tile and fills the "room" until it hits map boundaries or stone borders. Treats rooms as disjoint sets and stores a list of them. Calculates connectedness based on total empty spaces and the biggest room size, with one room connecting all empty tiles considered 100% connected. A 100% connected map has no isolated regions.

### Completeness

Steps chunkwise through the map checking if at least one tile in the chunk was made empty (touched by the generation algorithm). Completeness score is a ratio of touched chunks to total chunks, with a 100% complete map having touched at least 1 tile of all chunks. Generally very high for cellular automata but not for RandomWalk. 

### Overall

An average of connectedness and completeness to assess overall build quality.

## GridOps

Helpful functions for grid operations. Originally used in RandomWalk but moved to implement Scoring. 

| Function | Purpose |
|---|---|
|adjacent| Gives the count of neighboring tiles in a `radius`-block area of `type`. |
|getTouching| Returns a vector of neighboring tiles of `type` in WASD directions |
|touching| Returns true if at least one `type` tile touches the given position, false otherwise |

## Complexity

**n:** Total number of tiles in the grid
| Function | Time | Notes |
|---|---|---|
|**Random Walk** | | |
|canStep| O(log n) | Ordered set membership check |
|decorate| O(n) | Passes over all tiles |
|generateRandomWalk | O(nlog n) | Passes over all tiles with ordered set operations |
|**Scoring** | | |
|checkChunk| O(C^2logn) | C = `chunkSize` |
|expandRoom| O(nlog n) | n recursions with ordered set membership operations |
|score| O((S^2 + n)logn + r) | S = `grid.width` = `grid.height`, r = number of isolated rooms |
|**GridOps** | | |
|adjacent| O(r^2) | r = `radius` |
|getTouching| O(1) | |
|touching| O(1) | |

Average generation time of 150 ms, with faster times for harder difficulties due to less map fill.

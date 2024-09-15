# Assignment 1 — n-Puzzle Solver (A* Search)

Solves the **n-puzzle** (`n = k²−1` on a `k×k` grid) optimally using **A\*
search**, with two admissible heuristics. See the
[specification](spec/Assignment_1_N_Puzzle_description.pdf).

## Approach

A* expands the node minimizing `f(n) = g(n) + h(n)`, where `g` is the number of
moves so far and `h` is one of:

- **Hamming distance** — count of tiles out of place (blank excluded).
- **Manhattan distance** — sum of each tile's row+column distance from its goal.

A priority queue (open list) orders nodes by `f`; a closed list prevents
re-expansion, and the immediate parent is skipped when generating neighbours.

**Solvability check:** before searching, the board's parity is tested via the
inversion count (with the blank-row rule for even `k`), so unsolvable instances
are reported without a fruitless search.

The program reports the optimal move count, the solution path, and the number of
**explored vs expanded** nodes for each heuristic (illustrating how Manhattan
dominates Hamming).

## Source

- [`src/2005048.cpp`](src/2005048.cpp) — complete A* solver.

## Build & Run

```bash
g++ -std=c++17 -O2 src/2005048.cpp -o npuzzle
./npuzzle
```

Input: first the grid size `k`, then the `k×k` initial board row by row, using
`*` for the blank. Example:

```
3
7 2 4
6 * 5
8 3 1
```

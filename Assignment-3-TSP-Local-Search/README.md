# Assignment 3 — Travelling Salesman Problem (Local Search)

Approximate solutions to the (Euclidean) **TSP** combining **constructive** tour
builders with **perturbative** local-search improvers, benchmarked across 21
standard TSPLIB instances. See the
[specification](spec/cse_318_TSP_assignment_task.pdf).

## Approach

Each run builds an initial tour with a **constructive heuristic**, then improves
it with a **perturbative** local-search move — at least three from each category,
evaluated in combination:

**Constructive**
- Nearest Neighbour Heuristic (incl. semi-greedy top-k variants)
- Nearest / Cheapest / Farthest insertion
- Greedy edge / MST-based construction

**Perturbative (iterative improvement)**
- 2-opt / Or-opt edge exchanges
- Node Shift (move a city) and Node Swap (swap two cities)

For every benchmark, tour costs from each construction×improvement combination
are tabulated and compared against the known optimal.

## Layout

- [`src/`](src/) — `main.cpp`, `Heuristics.{cpp,h}` (the heuristics), `Utils.{cpp,h}`.
- [`benchmark_data/`](benchmark_data/) — the 21 TSPLIB `.tsp` instances
  (`berlin52`, `eil51`, `kroA100`, `a280`, `lin318`, …).
- [`results/tsp_results.csv`](results/tsp_results.csv) — generated results
  (cost per instance per method combination).
- [`spec/`](spec/) — task PDF plus reference papers (MST-based heuristic,
  fixed-radius near-neighbour search) and the source URLs.

## Build & Run

```bash
g++ -std=c++17 -O2 src/*.cpp -o tsp
# the program reads the .tsp files from the current directory, so run it
# where the benchmark instances live:
cp src_build/tsp benchmark_data/ 2>/dev/null; cd benchmark_data
../tsp        # writes tsp_results.csv
```

> Note: `main.cpp` opens each benchmark by filename (e.g. `berlin52.tsp`), so run
> the binary from the directory containing the `.tsp` files (or copy them next to
> the binary). Output is written to `tsp_results.csv`.

# CSE 318 — Artificial Intelligence Sessional

Assignments for the **CSE 318 (Artificial Intelligence Sessional)** course at the
Department of Computer Science and Engineering, **Bangladesh University of
Engineering and Technology (BUET)**.

- **Term:** Level-3, Term-2 (2024)
- **Student ID:** 2005048

> These assignments were completed and submitted on Moodle during the original
> course timeline (Sep–Dec 2024). They are being archived here afterwards; the
> commit dates are set to reflect the original submission timestamps.

## Assignments

| # | Topic | Technique | Language | Submitted |
|---|-------|-----------|----------|-----------|
| [1](Assignment-1-N-Puzzle-A-Star/) | n-Puzzle solver | A* search (Hamming & Manhattan heuristics) | C++ | 15 Sep 2024 |
| [2](Assignment-2-Adversarial-Search-Mancala/) | Mancala game player | Minimax + alpha-beta pruning | C++ | 24 Oct 2024 |
| [3](Assignment-3-TSP-Local-Search/) | Travelling Salesman Problem | Constructive + perturbative local search | C++ | 17 Nov 2024 |
| [4](Assignment-4-Decision-Tree/) | Car-evaluation classifier | Decision-tree learning (Info Gain / Gini) | C++ | 07 Dec 2024 |

Each assignment folder contains:

- `spec/` — the original problem specification (and reference material where provided).
- `src/` — my submitted source code.
- `dataset/` or `benchmark_data/` — input data, where applicable.
- `results/` — generated output / performance reports, where applicable.
- `README.md` — a summary of the task, my approach, and how to build/run it.

## Building

All four are standard C++ programs (compiled with `g++ -std=c++17`). See each
assignment's README for exact build and run commands.

## Note on Assignment 3

The original course archive for the TSP assignment also included a ~355 MB task
walkthrough video, which has been **omitted** here (it exceeds GitHub's file-size
limit and isn't part of the solution). The task PDF, reference papers, and all 21
`.tsp` benchmark instances are included.

## Academic Integrity

This code is published **after** the course concluded, for archival and portfolio
purposes only. If you are currently taking CSE 318, please do not copy.

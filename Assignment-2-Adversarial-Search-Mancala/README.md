# Assignment 2 — Adversarial Search: Mancala

A **Mancala** game player driven by **minimax with alpha-beta pruning**, with
several board-evaluation heuristics. See the
[specification](spec/Assignment-2-Adversarial-Search.pdf).

## Approach

The AI searches the game tree with **minimax + alpha-beta pruning** to a fixed
depth limit. Move generation, stone sowing, capture rules, extra-turn rules, and
end-game sweeping are handled by the game logic; the search picks the move
maximizing the chosen evaluation function.

### Heuristics

Increasingly informed evaluation functions (weighted combinations of strategic
factors):

1. `stones_in_my_storage − stones_in_opponents_storage`
2. `+ W₂·(stones_on_my_side − stones_on_opponents_side)`
3. `+ W₃·(additional_move_earned)`
4. `+ W₄·(stones_captured)`

Supports **Human vs AI** and **AI vs AI** auto-play, the latter useful for
comparing heuristics over many games (win/loss ratio).

## Source

| File | Role |
|------|------|
| [`src/main.cpp`](src/main.cpp) | Entry point — selects game mode. |
| [`src/playGame.{cpp,h}`](src/playGame.cpp) | Game loop / driver. |
| [`src/GameLogic.{cpp,h}`](src/GameLogic.cpp) | Mancala rules: sowing, capture, extra turns, terminal checks. |
| [`src/BoardState.{cpp,h}`](src/BoardState.cpp) | Board representation + move application. |
| [`src/heuristic.h`](src/heuristic.h) | The evaluation functions. |
| [`src/constants.h`](src/constants.h) | Shared constants (modes, weights, depth). |

## Build & Run

```bash
g++ -std=c++17 -O2 src/*.cpp -o mancala
./mancala
# Then choose: 1 = Human vs AI, 2 = AI vs AI
```

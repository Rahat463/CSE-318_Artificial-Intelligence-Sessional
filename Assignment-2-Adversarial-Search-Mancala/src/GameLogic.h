#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "BoardState.h"
#include <limits>

const double INF = std::numeric_limits<double>::infinity();
const int DEPTH_LIMIT = 10;

double minimax(BoardState &state, int depth, double alpha, double beta, bool maximizingPlayer, int heuristic);

#endif // GAME_LOGIC_H

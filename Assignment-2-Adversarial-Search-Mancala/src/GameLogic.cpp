#include "GameLogic.h"
#include <algorithm>

double minimax(BoardState& state, int depth, double alpha, double beta, bool maximizingPlayer, int heuristic) {
    if (depth == 0 || state.isGameOver()) return state.evaluateState(heuristic);

    std::vector<int> moves = state.availableMoves();
    if (maximizingPlayer) {
        double maxEval = -INF;
        for (int move : moves) {
            BoardState nextState = state;
            nextState.applyMove(move);
            double eval = minimax(nextState, depth - 1, alpha, beta, false, heuristic);
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        double minEval = INF;
        for (int move : moves) {
            BoardState nextState = state;
            nextState.applyMove(move);
            double eval = minimax(nextState, depth - 1, alpha, beta, true, heuristic);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

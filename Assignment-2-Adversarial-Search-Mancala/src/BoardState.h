#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include <vector>
#include <utility>
#include <iostream>

class BoardState
{
public:
    std::vector<int> board;
    bool isPlayer1Turn;
    int capturedStones;
    int additionalMovesWon;

    BoardState();
    std::vector<int> availableMoves() const;
    bool isGameOver() const;
    std::pair<int, int> calculateFinalScore() const;
    bool applyMove(int moveIndex);
    double evaluateState(int heuristic) const;
    void displayBoard() const; // New display method
};

#endif // BOARD_STATE_H

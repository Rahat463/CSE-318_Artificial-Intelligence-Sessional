#include "BoardState.h"
#include <algorithm>
#include <numeric>
#include <iomanip>
#include "heuristic.h"

using namespace std;

BoardState::BoardState() : board(14,4), isPlayer1Turn(true), capturedStones(0), additionalMovesWon(0) {
    board[6] = board[13] = 0;
}

vector<int> BoardState::availableMoves() const {
    vector<int> moves;
    int startIdx = isPlayer1Turn ? 0 : 7;
    for (int i = startIdx; i < startIdx + 6; i++) {
        if (board[i] > 0) moves.push_back(i);
    }
    random_shuffle(moves.begin(), moves.end());
    return moves;
}

bool BoardState::isGameOver() const {
    bool player1Empty = all_of(board.begin(), board.begin() + 6, [](int stones) { return stones == 0; });
    bool player2Empty = all_of(board.begin() + 7, board.begin() + 13, [](int stones) { return stones == 0; });
    return player1Empty || player2Empty;
}

pair<int, int> BoardState::calculateFinalScore() const {
    int p1Score = accumulate(board.begin(), board.begin() + 6, board[6]);
    int p2Score = accumulate(board.begin() + 7, board.begin() + 13, board[13]);
    return { p1Score, p2Score };
}

bool BoardState::applyMove(int moveIndex) {
    int stones = board[moveIndex];
    board[moveIndex] = 0;
    int position = moveIndex;

    while (stones > 0) {
        position = (position + 1) % 14;
        if (isPlayer1Turn && position == 13) continue;
        if (!isPlayer1Turn && position == 6) continue;
        board[position]++;
        stones--;
    }

    bool extraTurn = (isPlayer1Turn && position == 6) || (!isPlayer1Turn && position == 13);
    int oppositeIndex = 12 - position;

    if (isPlayer1Turn && position < 6 && board[position] == 1 && board[oppositeIndex] > 0) {
        board[6] += board[oppositeIndex] + board[position];
        capturedStones += board[oppositeIndex] + board[position];
        board[oppositeIndex] = board[position] = 0;
    } else if (!isPlayer1Turn && position >= 7 && position <= 12 && board[position] == 1 && board[oppositeIndex] > 0) {
        board[13] += board[oppositeIndex] + board[position];
        capturedStones -= board[oppositeIndex] + board[position];
        board[oppositeIndex] = board[position] = 0;
    }

    if (extraTurn) {
        additionalMovesWon += isPlayer1Turn ? 1 : -1;
    } else {
        isPlayer1Turn = !isPlayer1Turn;
    }

    return extraTurn;
}

double BoardState::evaluateState(int heuristic) const {
    int player1Storage = board[6], player2Storage = board[13];
    int player1Side = accumulate(board.begin(), board.begin() + 6, 0);
    int player2Side = accumulate(board.begin() + 7, board.begin() + 13, 0);
//

switch(heuristic){
    case 1:
    return  heuristicStorage(player1Storage,player2Storage);
    case 2:
    return  heuristicBins(player1Storage, player2Storage,player1Side,player2Side) ;
    case 3:
    return  heuristicAdditionalMoves(player1Storage, player2Storage,player1Side,player2Side,additionalMovesWon);
    case 4:
    return  heuristicCapture(player1Storage, player2Storage,player1Side,player2Side,additionalMovesWon,capturedStones);
    default:
    return 0;


}



}

void BoardState::displayBoard() const {
    cout << "\n\t\t\tP2\n\nIndex:\t";
    for (int i = 12; i >= 7; --i) {
        cout << i + 1 << "\t";
    }
    cout << "\n\t";
    for (int i = 12; i >= 7; --i) {
        cout << "-\t";
    }
    cout << "\nGems:\t";
    for (int i = 12; i >= 7; --i) {
        cout << board[i] << "\t";
    }
    cout << "\n\n" << board[13] << "\t\t\t\t\t\t\t" << board[6] << "\n\nGems:\t";
    for (int i = 0; i < 6; ++i) {
        cout << board[i] << "\t";
    }
    cout << "\n\t";
    for (int i = 0; i < 6; ++i) {
        cout << "-\t";
    }
    cout << "\nIndex:\t";
    for (int i = 0; i < 6; ++i) {
        cout << i + 1 << "\t";
    }
    cout << "\n\n\t\t\tP1\n" << endl;
}

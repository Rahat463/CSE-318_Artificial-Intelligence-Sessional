


#include "playGame.h"
#include <iostream>


using namespace std;



void playGame(GameMode mode) {
    BoardState state;
    int h1=2, h2=3;
    if (mode == AI_VS_AI) {
        cout << "Enter AI Player 1 Heuristic (1-4): ";
        cin >> h1;
        cout << "Enter AI Player 2 Heuristic (1-4): ";
        cin >> h2;
    }

    bool anotherTurn;
    while (!state.isGameOver()) {
        state.displayBoard();

        if (mode == HUMAN_VS_AI && state.isPlayer1Turn) {
            int move;
           
            while(true){
             cout << "Your move (1-6): ";
             cin >> move;
             if(move>=1 && move<=6 && state.board[move-1]>0) break;
             else{

                cout<<"wrong input! Enter valid move\n";
             }
            }
           
            anotherTurn = state.applyMove(move - 1);
        } else {
            int bestMove = -1;
            double bestValue = -INF;
           

            for (int move : state.availableMoves()) {
                BoardState nextState = state;
                anotherTurn = nextState.applyMove(move);
                double moveValue = minimax(nextState, DEPTH_LIMIT, -INF, INF, !anotherTurn, state.isPlayer1Turn ? h1 : h2);

               
                if (moveValue > bestValue) {
                    bestValue = moveValue;
                    bestMove = move;
                }
            }
            cout << "Move for AI: " << bestMove + 1 << endl;

            anotherTurn = state.applyMove(bestMove);
        }

        if (anotherTurn) {
            cout << "Another turn for player " << (state.isPlayer1Turn ? "1" : "2") << endl;
        }

    
    }

    state.displayBoard();
     pair<int, int> scores = state.calculateFinalScore();
        int p1Score = scores.first;
        int p2Score = scores.second;
    cout << "\nGame over!\n";
    cout << "Player 1: " << p1Score << "\nPlayer 2: " << p2Score << endl;
    if(p1Score>p2Score){
        cout<<"Player 1 wins!"<<endl;
    }
    else if(p1Score==p2Score){
        cout<<"It's a tie!"<<endl;
    }
    else{
        cout<<"Player 2 wins!"<<endl;
    }
}

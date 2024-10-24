#include "playGame.h"
#include <iostream>

using namespace std;

int main()
{
    int gameMode;
    cout << "Select Game Mode (1 for Human vs AI, 2 for AI vs AI): ";
    cin >> gameMode;
    if(gameMode!=1&&gameMode!=2) {
        cout<<"Enter valid game mode"<<endl;
        return 0;
    }
    playGame(gameMode == 1 ? HUMAN_VS_AI : AI_VS_AI);
    return 0;
}

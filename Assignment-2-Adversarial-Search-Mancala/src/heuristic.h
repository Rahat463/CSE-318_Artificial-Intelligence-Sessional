#ifndef HEURISTIC_H
#define HEURISTIC_H

#include "constants.h"
double  heuristicStorage(int player1Storage, int player2Storage){
    return player1Storage-player2Storage;
}
double heuristicBins(int player1Storage,int  player2Storage,int player1Side,int player2Side) 
{
     return WEIGHT_STORAGE * (player1Storage - player2Storage) + WEIGHT_BINS* (player1Side - player2Side);
}
double heuristicAdditionalMoves(int player1Storage,int  player2Storage,int player1Side,int player2Side,int additionalMovesWon){
    double temp=heuristicBins(player1Storage,player2Storage,player1Side,player2Side);
      return temp+ WEIGHT_AD_MOVES*additionalMovesWon;
}
double  heuristicCapture(int player1Storage,int  player2Storage, int player1Side,int player2Side,int additionalMovesWon,int capturedStones){
   double temp=heuristicAdditionalMoves(player1Storage,player2Storage,player1Side,player2Side,additionalMovesWon);
   return temp+WEIGHT_CAPTURE*capturedStones;
}



#endif
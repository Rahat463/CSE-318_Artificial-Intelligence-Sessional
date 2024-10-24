#ifndef PLAY_GAME_H
#define PLAY_GAME_H

#include "BoardState.h"
#include "GameLogic.h"

enum GameMode { HUMAN_VS_AI, AI_VS_AI };

void playGame(GameMode mode);

#endif // PLAY_GAME_H

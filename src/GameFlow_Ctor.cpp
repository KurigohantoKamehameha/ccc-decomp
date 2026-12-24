#include "game/game_flow.h"

extern "C" GameFlow *GameFlow_Ctor(GameFlow *gameFlow)
{
    gameFlow->scene = 0;
    gameFlow->phase = 0;
    gameFlow->onClose = 0;
    gameFlow->onOpened = 0;
    gameFlow->loadScene = 0;
    gameFlow->loadPhase = 0;
    return gameFlow;
}

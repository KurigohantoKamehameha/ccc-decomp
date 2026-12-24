#include "game/game_flow.h"
#include "game/game_flow_funcs.h"

GameFlow *GameFlow_Ctor(GameFlow *gameFlow)
{
    gameFlow->scene = 0;
    gameFlow->phase = 0;
    gameFlow->onClose = 0;
    gameFlow->onOpened = 0;
    gameFlow->loadScene = 0;
    gameFlow->loadPhase = 0;
    return gameFlow;
}

#include "game/game_flow.h"
#include "game/game_flow_funcs.h"

void GameFlow_SetOnOpened(GameFlow *gameFlow, int x)
{
    gameFlow->onOpened = x;
}

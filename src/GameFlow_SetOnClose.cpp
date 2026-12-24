#include "game/game_flow.h"
#include "game/game_flow_funcs.h"

void GameFlow_SetOnClose(GameFlow *gameFlow, int x)
{
    gameFlow->onClose = x;
}

#include "game/game_flow.h"

extern "C" void GameFlow_SetOnClose(GameFlow *gameFlow, int x)
{
    gameFlow->onClose = x;
}

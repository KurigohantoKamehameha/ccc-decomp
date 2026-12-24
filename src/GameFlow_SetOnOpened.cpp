#include "game/game_flow.h"

extern "C" void GameFlow_SetOnOpened(GameFlow *gameFlow, int x)
{
    gameFlow->onOpened = x;
}

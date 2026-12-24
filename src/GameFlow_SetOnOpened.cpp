#include "game/game_flow.h"

extern "C" void GameFlow_SetOnOpened(GameFlow *s, int x)
{
    s->onOpened = x;
}

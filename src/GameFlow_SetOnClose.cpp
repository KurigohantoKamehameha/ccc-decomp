#include "game/game_flow.h"

extern "C" void GameFlow_SetOnClose(GameFlow *s, int x)
{
    s->onClose = x;
}

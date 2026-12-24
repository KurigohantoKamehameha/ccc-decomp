#include "game/game_funcs.h"

extern "C" int g_CatchUpStep;

void Game_SetCatchUpStep(int v)
{
    g_CatchUpStep = v;
}

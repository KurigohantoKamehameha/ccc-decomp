#include "game/game_funcs.h"

extern "C" int g_CatchUpStep;

int Game_IsCatchUpStep(void)
{
    return g_CatchUpStep;
}

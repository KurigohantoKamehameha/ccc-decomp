#include "game/game_over_funcs.h"

extern "C" int g_GameOverResult;

int GameOver_GetResult(void)
{
    return g_GameOverResult;
}

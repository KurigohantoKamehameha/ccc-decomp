#include "game/save.h"
#include "game/game_state_funcs.h"

int GameState_NextSerial(void)
{
    int v = g_GameState.serial++;
    if (!(v < 10000))
        v = 0;
    return v;
}

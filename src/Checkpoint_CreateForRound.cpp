#include "game/save.h"
#include "game/checkpoint_funcs.h"
#include "game/day_funcs.h"
#include "game/var_funcs.h"

void Checkpoint_CreateForRound(void)
{
    int result = Day_GetRound();
    g_Save.checkpointRound = result;
    Var_Set(0x32, 0);
    Var_Set(0x33, 0);
    Var_Set(0x34, 0);
    Var_Set(0x35, 0);
    if (g_Save.checkpointRound <= 0) {
        return;
    }
    Checkpoint_Create(g_Save.checkpointRound);
}

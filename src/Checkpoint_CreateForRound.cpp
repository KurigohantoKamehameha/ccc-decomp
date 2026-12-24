#include "game/funcs.h"
#include "game/save.h"
extern "C" int Day_GetRound();
extern "C" int Checkpoint_Create(int);

extern "C" void Checkpoint_CreateForRound(void)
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

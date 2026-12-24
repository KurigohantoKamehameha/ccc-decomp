#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"

void LoadWait_Open(void)
{
    if (g_LoadWait)
        LoadWait_ShowScreen(g_LoadWait);
}

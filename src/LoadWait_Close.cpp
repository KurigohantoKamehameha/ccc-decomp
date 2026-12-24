#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"

void LoadWait_Close(void)
{
    if (g_LoadWait)
        LoadWait_HideScreen(g_LoadWait);
}

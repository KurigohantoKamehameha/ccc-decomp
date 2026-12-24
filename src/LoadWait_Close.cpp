#include "game/load_wait_funcs.h"

extern "C" void *g_LoadWait;

void LoadWait_Close(void)
{
    if (g_LoadWait)
        LoadWait_HideScreen(g_LoadWait);
}

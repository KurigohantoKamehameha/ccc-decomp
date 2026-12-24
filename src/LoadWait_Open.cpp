#include "game/load_wait_funcs.h"

extern "C" void *g_LoadWait;

void LoadWait_Open(void)
{
    if (g_LoadWait)
        LoadWait_ShowScreen(g_LoadWait);
}

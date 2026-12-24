#include "game/task.h"
#include "game/load_wait_funcs.h"
extern "C" Task *g_LoadWait;

void LoadWait_Destroy(void)
{
    if (g_LoadWait) {
        delete g_LoadWait;
        g_LoadWait = 0;
    }
}

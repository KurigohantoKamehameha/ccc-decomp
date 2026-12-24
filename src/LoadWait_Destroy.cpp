#include "game/task.h"
extern "C" Task *g_LoadWait;

extern "C" void LoadWait_Destroy(void)
{
    if (g_LoadWait) {
        delete g_LoadWait;
        g_LoadWait = 0;
    }
}

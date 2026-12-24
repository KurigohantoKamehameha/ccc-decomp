#include "game/task.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"

void LoadWait_Destroy(void)
{
    if (((Task *)g_LoadWait)) {
        delete ((Task *)g_LoadWait);
        g_LoadWait = 0;
    }
}

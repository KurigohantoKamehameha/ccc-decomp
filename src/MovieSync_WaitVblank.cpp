#include "game/movie_sync_funcs.h"

extern "C" int sceDisplayWaitVblankStart();

int MovieSync_WaitVblank(void *arg0)
{
    int ret = 0x0;
    sceDisplayWaitVblankStart();
    return ret;
}

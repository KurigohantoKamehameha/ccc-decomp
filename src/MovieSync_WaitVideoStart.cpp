#include "game/movie_sync.h"

extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);

extern "C" int MovieSync_WaitVideoStart(MovieSync *p0)
{
    int ret = 0x0;
    sceKernelWaitEventFlag(p0->flag, 0x4, 0x1, 0, 0);
    return ret;
}

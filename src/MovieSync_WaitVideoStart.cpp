#include "game/movie_sync.h"

extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);

extern "C" int MovieSync_WaitVideoStart(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelWaitEventFlag(movieSync->flag, 0x4, 0x1, 0, 0);
    return ret;
}

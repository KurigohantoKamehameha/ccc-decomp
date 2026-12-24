#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);

int MovieSync_WaitVideoStart(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelWaitEventFlag(movieSync->flag, 0x4, 0x1, 0, 0);
    return ret;
}

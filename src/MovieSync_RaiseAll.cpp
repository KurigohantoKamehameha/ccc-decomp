#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelSetEventFlag(int, int);

int MovieSync_RaiseAll(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0xFF);
    sceKernelSetEventFlag(movieSync->flag, 0xFFFF);
    return ret;
}

#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" int MovieSync_RaiseAll(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0xFF);
    sceKernelSetEventFlag(movieSync->flag, 0xFFFF);
    return ret;
}

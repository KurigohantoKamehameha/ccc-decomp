#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" int MovieSync_RaiseAll(MovieSync *p0)
{
    int ret = 0x0;
    MovieSync_SetFlag(p0, 0xFF);
    sceKernelSetEventFlag(p0->flag, 0xFFFF);
    return ret;
}

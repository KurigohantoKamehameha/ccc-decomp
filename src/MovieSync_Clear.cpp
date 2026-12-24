#include "game/movie_sync.h"

extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int MovieFlags_Clear(int);

extern "C" int MovieSync_Clear(MovieSync *p0)
{
    int ret = 0x0;
    sceKernelClearEventFlag(p0->flag, 0);
    MovieFlags_Clear(((int)p0->buffer));
    return ret;
}

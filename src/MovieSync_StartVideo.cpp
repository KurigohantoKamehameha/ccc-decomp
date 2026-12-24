#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" int MovieSync_StartVideo(MovieSync *p0)
{
    int ret = 0x0;
    MovieSync_SetFlag(p0, 0x4);
    sceKernelSetEventFlag(p0->flag, 0x4);
    return ret;
}

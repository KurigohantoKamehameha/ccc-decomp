#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" int MovieSync_StartAudio(MovieSync *p0)
{
    MovieSync_SetFlag(p0, 0x8);
    int r1 = sceKernelSetEventFlag(p0->flag, 0x8);
    return r1;
}

#include "game/movie_sync.h"

extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);

extern "C" int MovieSync_WaitAudioStart(MovieSync *p0)
{
    int r0 = sceKernelWaitEventFlag(p0->flag, 0x8, 0x1, 0, 0);
    return r0;
}

#include "game/movie_flags.h"

extern "C" int sceKernelUnlockMutex(int, int);

extern "C" int MovieFlags_Unlock(MovieFlags *p0)
{
    int ret = 0x0;
    if (!(p0->mutex <= 0)) {
        sceKernelUnlockMutex(p0->mutex, 0x1);
    }
    return ret;
}

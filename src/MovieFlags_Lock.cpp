#include "game/movie_flags.h"

extern "C" int sceKernelLockMutex(int, int, int);

extern "C" int MovieFlags_Lock(MovieFlags *p0)
{
    int ret = 0x0;
    if (!(p0->mutex <= 0)) {
        sceKernelLockMutex(p0->mutex, 0x1, 0);
    }
    return ret;
}

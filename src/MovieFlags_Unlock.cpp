#include "game/movie_flags.h"

extern "C" int sceKernelUnlockMutex(int, int);

extern "C" int MovieFlags_Unlock(MovieFlags *movieFlags)
{
    int ret = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelUnlockMutex(movieFlags->mutex, 0x1);
    }
    return ret;
}

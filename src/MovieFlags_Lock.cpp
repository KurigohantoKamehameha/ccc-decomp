#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"

extern "C" int sceKernelLockMutex(int, int, int);

int MovieFlags_Lock(MovieFlags *movieFlags)
{
    int ret = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelLockMutex(movieFlags->mutex, 0x1, 0);
    }
    return ret;
}

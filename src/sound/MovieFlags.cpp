#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"

extern "C" {
int sceKernelDeleteMutex(int);
extern int sceKernelLockMutex(int, int, int);
extern int sceKernelUnlockMutex(int, int);
}

int MovieFlags_Release(MovieFlags *movieFlags)
{
    int result = 0;
    if (movieFlags->mutex > 0) {
        sceKernelDeleteMutex(movieFlags->mutex);
        movieFlags->mutex = 0;
    }
    movieFlags->flags = 0;
    return result;
}

int MovieFlags_Clear(MovieFlags *movieFlags)
{
    int result = 0x0;
    MovieFlags_Lock(movieFlags);
    movieFlags->flags = 0;
    MovieFlags_Unlock(movieFlags);
    return result;
}

int MovieFlags_Set(void *movieFlags, int flags)
{
    int result;
    result = 0;
    MovieFlags_Lock((MovieFlags *)movieFlags);
    ((MovieFlags *)movieFlags)->flags |= flags;
    MovieFlags_Unlock((MovieFlags *)movieFlags);
    return result;
}

int MovieFlags_Get(MovieFlags *movieFlags, int *out)
{
    int result = 0;
    MovieFlags_Lock(movieFlags);
    *out = movieFlags->flags;
    MovieFlags_Unlock(movieFlags);
    return result;
}

int MovieFlags_Lock(MovieFlags *movieFlags)
{
    int result = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelLockMutex(movieFlags->mutex, 0x1, 0);
    }
    return result;
}

int MovieFlags_Unlock(MovieFlags *movieFlags)
{
    int result = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelUnlockMutex(movieFlags->mutex, 0x1);
    }
    return result;
}

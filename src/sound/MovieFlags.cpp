#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"

extern "C" {
int sceKernelDeleteMutex(int);
extern int sceKernelLockMutex(int, int, int);
extern int sceKernelUnlockMutex(int, int);
}

int MovieFlags_Release(MovieFlags *movieFlags)
{
    int r = 0;
    if (((int *)movieFlags)[0] > 0) {
        sceKernelDeleteMutex(((int *)movieFlags)[0]);
        ((int *)movieFlags)[0] = 0;
    }
    ((int *)movieFlags)[1] = 0;
    return r;
}

int MovieFlags_Clear(MovieFlags *movieFlags)
{
    int ret = 0x0;
    MovieFlags_Lock(movieFlags);
    movieFlags->flags = 0;
    MovieFlags_Unlock(movieFlags);
    return ret;
}

int MovieFlags_Set(void *arg0, int arg1)
{
    int new_var;
    new_var = 0;
    MovieFlags_Lock((MovieFlags *)arg0);
    *((int *)(((signed char *)arg0) + 4)) = (int)((*((int *)(((signed char *)arg0) + 4))) | arg1);
    MovieFlags_Unlock((MovieFlags *)arg0);
    return new_var;
}

int MovieFlags_Get(MovieFlags *movieFlags, int *out)
{
    int r = 0;
    MovieFlags_Lock(movieFlags);
    *out = movieFlags->flags;
    MovieFlags_Unlock(movieFlags);
    return r;
}

int MovieFlags_Lock(MovieFlags *movieFlags)
{
    int ret = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelLockMutex(movieFlags->mutex, 0x1, 0);
    }
    return ret;
}

int MovieFlags_Unlock(MovieFlags *movieFlags)
{
    int ret = 0x0;
    if (!(movieFlags->mutex <= 0)) {
        sceKernelUnlockMutex(movieFlags->mutex, 0x1);
    }
    return ret;
}

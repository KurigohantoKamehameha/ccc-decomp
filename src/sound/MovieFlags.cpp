#include "game/addr.h"
#include "game/movie_flags.h"
#include "game/libc_funcs.h"
#include "game/movie_flags_funcs.h"
#include "game/mutex_funcs.h"

extern "C" {
int sceKernelCreateMutex(const char *name, int attr, int count, void *opt);
int sceKernelDeleteMutex(int);
extern int sceKernelLockMutex(int, int, Addr);
extern int sceKernelUnlockMutex(int, int);
}

typedef struct Mutex {
    int id;
    int f4;
} Mutex;

int Mutex_Init(MovieFlags *movieFlags)
{
    Mutex *mutex = (Mutex *)movieFlags;
    int result = 0;
    memset(mutex, 0, 8);
    mutex->id = sceKernelCreateMutex("t_statusMutex", 0, 0, 0);
    if (mutex->id < 0)
        result = mutex->id;
    return result;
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

#include "game/libc_funcs.h"
#include "game/mutex_funcs.h"

extern "C" {
typedef struct Mutex {
    int id;
    int f4;
} Mutex;

extern char D_08A1D400[1];
int sceKernelCreateMutex(const char *name, int attr, int count, void *opt);

int Mutex_Init(MovieFlags *movieFlags)
{
    Mutex *mutex = (Mutex *)movieFlags;
    int result = 0;
    memset(mutex, 0, 8);
    mutex->id = sceKernelCreateMutex(D_08A1D400, 0, 0, 0);
    if (mutex->id < 0)
        result = mutex->id;
    return result;
}
}

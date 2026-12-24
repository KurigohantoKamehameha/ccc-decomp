#include "game/movie_flags_funcs.h"

extern "C" {
int sceKernelDeleteMutex(int);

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
}

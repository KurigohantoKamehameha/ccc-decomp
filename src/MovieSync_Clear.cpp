#include "game/movie_sync.h"

extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int MovieFlags_Clear(int);

extern "C" int MovieSync_Clear(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelClearEventFlag(movieSync->flag, 0);
    MovieFlags_Clear(((int)movieSync->buffer));
    return ret;
}

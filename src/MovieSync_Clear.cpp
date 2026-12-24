#include "game/movie_sync.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelClearEventFlag(int, int);

int MovieSync_Clear(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelClearEventFlag(movieSync->flag, 0);
    MovieFlags_Clear((MovieFlags *)movieSync->buffer);
    return ret;
}

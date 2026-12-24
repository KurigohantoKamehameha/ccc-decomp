#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelSetEventFlag(int, int);

int MovieSync_StartVideo(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0x4);
    sceKernelSetEventFlag(movieSync->flag, 0x4);
    return ret;
}

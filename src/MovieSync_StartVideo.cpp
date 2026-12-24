#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" int MovieSync_StartVideo(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0x4);
    sceKernelSetEventFlag(movieSync->flag, 0x4);
    return ret;
}

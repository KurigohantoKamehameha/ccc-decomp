#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelSetEventFlag(int, int);

void MovieSync_StartAudio(MovieSync *movieSync)
{
    MovieSync_SetFlag(movieSync, 0x8);
    sceKernelSetEventFlag(movieSync->flag, 0x8);
}

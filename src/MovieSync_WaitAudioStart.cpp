#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"

extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);

void MovieSync_WaitAudioStart(MovieSync *movieSync)
{
    sceKernelWaitEventFlag(movieSync->flag, 0x8, 0x1, 0, 0);
}

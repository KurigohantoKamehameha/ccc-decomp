#include "game/movie_sync.h"

extern "C" int MovieSync_SetFlag(MovieSync *, int);
extern "C" int sceKernelSetEventFlag(int, int);

extern "C" void MovieSync_StartAudio(MovieSync *movieSync)
{
    MovieSync_SetFlag(movieSync, 0x8);
    sceKernelSetEventFlag(movieSync->flag, 0x8);
}

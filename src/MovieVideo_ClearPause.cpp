#include "game/movie_video.h"

extern "C" int sceKernelClearEventFlag(int, int);

extern "C" int MovieVideo_ClearPause(MovieVideo *p0)
{
    int r0 = sceKernelClearEventFlag(p0->event, 0);
    return r0;
}

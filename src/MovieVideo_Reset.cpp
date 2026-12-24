#include "game/movie_video.h"

extern "C" int g_MovieShownFrames;
extern "C" int g_MovieMissedFrames;
extern "C" int MovieVideo_SetMode(MovieVideo *, int);
extern "C" int sceKernelClearEventFlag(int, int);

extern "C" int MovieVideo_Reset(MovieVideo *p0)
{
    g_MovieShownFrames = 0;
    g_MovieMissedFrames = 0;
    p0->writeIndex = 0;
    p0->readIndex = 0;
    p0->queued = 0;
    p0->scale = 0x1;
    MovieVideo_SetMode(p0, 0x1);
    sceKernelClearEventFlag(p0->event, 0);
    return 0;
}

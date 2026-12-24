#include "game/movie_video.h"

extern "C" int g_MovieShownFrames;
extern "C" int g_MovieMissedFrames;
extern "C" int MovieVideo_SetMode(MovieVideo *, int);
extern "C" int sceKernelClearEventFlag(int, int);

extern "C" int MovieVideo_Reset(MovieVideo *movieVideo)
{
    g_MovieShownFrames = 0;
    g_MovieMissedFrames = 0;
    movieVideo->writeIndex = 0;
    movieVideo->readIndex = 0;
    movieVideo->queued = 0;
    movieVideo->scale = 0x1;
    MovieVideo_SetMode(movieVideo, 0x1);
    sceKernelClearEventFlag(movieVideo->event, 0);
    return 0;
}

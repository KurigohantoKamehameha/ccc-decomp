#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);

int MovieVideo_SetWindow(MovieVideo *movieVideo, int p1, int p2)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    movieVideo->windowX = p1;
    movieVideo->windowY = p2;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

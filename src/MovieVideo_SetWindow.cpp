#include "game/movie_video.h"

extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);

extern "C" int MovieVideo_SetWindow(MovieVideo *p0, int p1, int p2)
{
    sceKernelWaitSema(p0->sema, 0x1, 0);
    p0->windowX = p1;
    p0->windowY = p2;
    sceKernelSignalSema(p0->sema, 0x1);
    return 0;
}

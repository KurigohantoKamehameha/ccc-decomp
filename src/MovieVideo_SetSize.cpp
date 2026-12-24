#include "game/movie_video.h"

extern "C" int MovieVideo_SetSize(MovieVideo *p0, int p1, int p2, int p3, int p4)
{
    p0->sema = p1;
    p0->frames = (void *)(p3);
    p0->event = p2;
    p0->frameBuffer = (void *)(p4);
    return 0;
}

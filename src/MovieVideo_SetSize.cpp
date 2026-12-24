#include "game/movie_video.h"

extern "C" int MovieVideo_SetSize(MovieVideo *movieVideo, int p1, int p2, int p3, int p4)
{
    movieVideo->sema = p1;
    movieVideo->frames = (void *)(p3);
    movieVideo->event = p2;
    movieVideo->frameBuffer = (void *)(p4);
    return 0;
}

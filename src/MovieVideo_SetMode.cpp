#include "game/movie_video.h"

extern "C" int MovieVideo_SetMode(MovieVideo *p0, int p1)
{
    p0->mode = p1;
    return 0;
}

#include "game/movie_video.h"

extern "C" int MovieVideo_GetCount(MovieVideo *s)
{
    return s->queued;
}

#include "game/movie_video.h"

extern "C" int MovieVideo_GetFreeCount(MovieVideo *p0)
{
    return (p0->frameCount - p0->queued);
}

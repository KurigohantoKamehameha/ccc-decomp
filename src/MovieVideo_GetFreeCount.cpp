#include "game/movie_video.h"

extern "C" int MovieVideo_GetFreeCount(MovieVideo *movieVideo)
{
    return (movieVideo->frameCount - movieVideo->queued);
}

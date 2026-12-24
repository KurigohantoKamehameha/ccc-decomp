#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

int MovieVideo_GetFreeCount(MovieVideo *movieVideo)
{
    return (movieVideo->frameCount - movieVideo->queued);
}

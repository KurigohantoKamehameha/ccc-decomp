#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

int MovieVideo_GetCount(MovieVideo *movieVideo)
{
    return movieVideo->queued;
}

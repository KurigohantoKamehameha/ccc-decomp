#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

int MovieVideo_SetMode(MovieVideo *movieVideo, int p1)
{
    movieVideo->mode = p1;
    return 0;
}

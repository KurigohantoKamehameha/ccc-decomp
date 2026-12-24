#include "game/movie_video.h"

extern "C" int MovieVideo_SetMode(MovieVideo *movieVideo, int p1)
{
    movieVideo->mode = p1;
    return 0;
}

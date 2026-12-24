#include "game/movie_video.h"

extern "C" int MovieVideo_GetMode(MovieVideo *movieVideo)
{
    return movieVideo->mode;
}

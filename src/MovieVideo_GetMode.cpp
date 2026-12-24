#include "game/movie_video.h"

extern "C" int MovieVideo_GetMode(MovieVideo *s)
{
    return s->mode;
}

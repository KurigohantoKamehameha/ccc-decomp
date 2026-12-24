#include "game/movie_video_funcs.h"

int MovieVideo_ClearWindow(MovieVideo *movieVideo)
{
    MovieVideo_SetWindow(movieVideo, 0, 0);
    return 0;
}

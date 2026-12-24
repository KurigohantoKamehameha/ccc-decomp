#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

extern "C" int sceKernelClearEventFlag(int, int);

void MovieVideo_ClearPause(MovieVideo *movieVideo)
{
    sceKernelClearEventFlag(movieVideo->event, 0);
}

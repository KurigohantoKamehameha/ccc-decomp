#include "game/movie_video.h"

extern "C" int sceKernelClearEventFlag(int, int);

extern "C" void MovieVideo_ClearPause(MovieVideo *movieVideo)
{
    sceKernelClearEventFlag(movieVideo->event, 0);
}

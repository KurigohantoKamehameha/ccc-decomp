#include "game/movie_video.h"

extern "C" int MovieSync_GetFlags(int, void *);
extern "C" int MovieVideo_SetMode(MovieVideo *, int);

extern "C" int MovieVideo_IsEnd(MovieVideo *movieVideo)
{
    int l0;
    MovieSync_GetFlags(movieVideo->thread, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    MovieVideo_SetMode(movieVideo, 0xFF);
    return 0x1;
}

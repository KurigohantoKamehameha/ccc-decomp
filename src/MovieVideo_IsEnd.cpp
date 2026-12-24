#include "game/movie_video.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_video_funcs.h"

int MovieVideo_IsEnd(MovieVideo *movieVideo)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieVideo->thread, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    MovieVideo_SetMode(movieVideo, 0xFF);
    return 0x1;
}

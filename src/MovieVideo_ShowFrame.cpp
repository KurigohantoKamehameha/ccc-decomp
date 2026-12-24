#include "game/movie_video.h"
#include "game/gfx_funcs.h"
#include "game/movie_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_video_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
int MovieVideo_ShowFrame(MovieVideo *movieVideo)
{
    if (MovieVideo_GetMode(movieVideo) == 1 || MovieVideo_GetMode(movieVideo) == 0xFF) {
        Movie_ConvertFrame(movieVideo, (void *)(((int *)movieVideo->frames)[movieVideo->readIndex]));
        sceGuSync(0, 0);
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
        MovieSync_WaitVblank((void *)movieVideo->thread);
        Gfx_SwapBuffers();
    } else {
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
    }
    return 0;
}
}

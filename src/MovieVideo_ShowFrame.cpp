#include "game/movie_video.h"

extern "C" {
int MovieVideo_GetMode(MovieVideo *);
void Movie_ConvertFrame(MovieVideo *, int);
void sceGuSync(int, int);
int MovieSync_WaitVblank(int);
void Gfx_SwapBuffers(void);

int MovieVideo_ShowFrame(MovieVideo *movieVideo)
{
    if (MovieVideo_GetMode(movieVideo) == 1 || MovieVideo_GetMode(movieVideo) == 0xFF) {
        Movie_ConvertFrame(movieVideo, ((int *)movieVideo->frames)[movieVideo->readIndex]);
        sceGuSync(0, 0);
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
        MovieSync_WaitVblank(movieVideo->thread);
        Gfx_SwapBuffers();
    } else {
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
    }
    return 0;
}
}

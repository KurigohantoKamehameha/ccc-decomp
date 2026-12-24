#include "game/movie_video.h"

extern "C" {
int MovieVideo_GetMode(MovieVideo *);
void Movie_ConvertFrame(MovieVideo *, int);
void sceGuSync(int, int);
int MovieSync_WaitVblank(int);
void Gfx_SwapBuffers(void);

int MovieVideo_ShowFrame(MovieVideo *m)
{
    if (MovieVideo_GetMode(m) == 1 || MovieVideo_GetMode(m) == 0xFF) {
        Movie_ConvertFrame(m, ((int *)m->frames)[m->readIndex]);
        sceGuSync(0, 0);
        m->readIndex = (m->readIndex + 1) % m->frameCount;
        MovieSync_WaitVblank(m->thread);
        Gfx_SwapBuffers();
    } else {
        m->readIndex = (m->readIndex + 1) % m->frameCount;
    }
    return 0;
}
}

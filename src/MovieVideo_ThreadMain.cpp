#include "game/movie_video.h"
#include "game/movie_time.h"

extern "C" {
extern int g_MovieShownFrames;
extern int g_MovieMissedFrames;
extern void MovieSync_WaitVideoStart(int);
extern void sceGuDisplay(int);
extern int MovieVideo_IsEnd(MovieVideo *);
extern int MovieVideo_GetCount(MovieVideo *);
extern int MovieVideo_IsPaused(MovieVideo *);
extern int sceKernelDelayThread(unsigned int);
extern void MovieVideo_ClearPause(MovieVideo *);
extern int MovieTime_CompareAv(MovieTime *);
extern void MovieVideo_SetMode(MovieVideo *, int);
extern int MovieVideo_GetMode(MovieVideo *);
extern void MovieVideo_ShowFrame(MovieVideo *);
extern int sceKernelWaitSema(int, int, void *);
extern int sceKernelSignalSema(int, int);
extern void MovieSync_WaitVblank(int);
extern void Gfx_SwapBuffers(void);
extern void MovieSync_SetFlag(int, int);
extern int sceKernelExitThread(int);

int MovieVideo_ThreadMain(unsigned int argc, MovieTime **argv)
{
    MovieTime *a = *argv;
    MovieVideo *s = (MovieVideo *)a->video;
    MovieSync_WaitVideoStart(s->thread);
    sceGuDisplay(1);
    for (;;) {
        if (MovieVideo_IsEnd(s) && !MovieVideo_GetCount(s))
            break;
        if (MovieVideo_IsPaused(s) == 1) {
            sceKernelDelayThread(1000000);
            MovieVideo_ClearPause(s);
        }
        MovieVideo_SetMode(s, MovieTime_CompareAv(a));
        if (MovieVideo_GetCount(s) > 0) {
            if (MovieVideo_GetMode(s) != 4) {
                MovieVideo_ShowFrame(s);
                sceKernelWaitSema(s->sema, 1, 0);
                s->queued--;
                sceKernelSignalSema(s->sema, 1);
                g_MovieShownFrames++;
            }
        } else {
            g_MovieMissedFrames++;
        }
        MovieSync_WaitVblank(s->thread);
    }
    MovieSync_WaitVblank(s->thread);
    Gfx_SwapBuffers();
    MovieSync_SetFlag(s->thread, 0x40);
    sceKernelExitThread(0);
    return 0;
}
}

#include "game/movie_video.h"
#include "game/movie_time.h"
#include "game/gfx_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
extern int g_MovieShownFrames;
extern int g_MovieMissedFrames;
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelWaitSema(int, int, void *);
extern int sceKernelSignalSema(int, int);
extern int sceKernelExitThread(int);

int MovieVideo_ThreadMain(unsigned int argc, MovieTime **argv)
{
    MovieTime *a = *argv;
    MovieVideo *s = (MovieVideo *)a->video;
    MovieSync_WaitVideoStart((MovieSync *)s->thread);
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
        MovieSync_WaitVblank((void *)s->thread);
    }
    MovieSync_WaitVblank((void *)s->thread);
    Gfx_SwapBuffers();
    MovieSync_SetFlag((MovieSync *)s->thread, 0x40);
    sceKernelExitThread(0);
    return 0;
}
}

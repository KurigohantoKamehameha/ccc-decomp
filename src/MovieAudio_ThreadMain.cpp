#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_sync_funcs.h"

extern "C" {
typedef struct X {
    int a;
    MovieAudio *c;
} X;

extern int g_MovieAudioPlayed;
extern int g_MovieAudioMissed;
int sceKernelWaitSema(int, int, void *);
int sceKernelSignalSema(int, int);
int sceKernelDelayThread(unsigned int);
int func_0899A090(int);
int sceKernelExitThread(int);

int MovieAudio_ThreadMain(unsigned int argc, void *argpArg)
{
    X **argp = (X **)argpArg;
    MovieAudio *c = (*argp)->c;
    MovieSync_WaitAudioStart((MovieSync *)c->sync);
    MovieSync_WaitVblank((void *)c->sync);
    for (;;) {
        if (MovieAudio_IsEnd(c) && !MovieAudio_GetCount(c))
            break;
        if (MovieAudio_GetCount(c) > 0) {
            MovieAudio_OutputCurrent(c);
            sceKernelWaitSema(c->sema, 1, 0);
            c->filledCount--;
            sceKernelSignalSema(c->sema, 1);
            g_MovieAudioPlayed++;
        } else {
            g_MovieAudioMissed++;
            sceKernelDelayThread(1000);
        }
    }
    while (func_0899A090(0))
        sceKernelDelayThread(1000);
    MovieSync_SetFlag((MovieSync *)c->sync, 0x80);
    sceKernelExitThread(0);
    return 0;
}
}

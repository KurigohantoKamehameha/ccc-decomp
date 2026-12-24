#include "game/movie_audio.h"

extern "C" {
typedef struct X {
    int a;
    MovieAudio *c;
} X;

extern int g_MovieAudioPlayed;
extern int g_MovieAudioMissed;
void MovieSync_WaitAudioStart(int);
void MovieSync_WaitVblank(int);
int MovieAudio_IsEnd(MovieAudio *);
int MovieAudio_GetCount(MovieAudio *);
void MovieAudio_OutputCurrent(MovieAudio *);
int sceKernelWaitSema(int, int, void *);
int sceKernelSignalSema(int, int);
int sceKernelDelayThread(unsigned int);
int func_0899A090(int);
void MovieSync_SetFlag(int, int);
int sceKernelExitThread(int);

int MovieAudio_ThreadMain(unsigned int argc, void *argpArg)
{
    X **argp = (X **)argpArg;
    MovieAudio *c = (*argp)->c;
    MovieSync_WaitAudioStart(c->sync);
    MovieSync_WaitVblank(c->sync);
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
    MovieSync_SetFlag(c->sync, 0x80);
    sceKernelExitThread(0);
    return 0;
}
}

#include "game/movie_audio.h"

typedef struct X { int a; MovieAudio *c; } X;
extern int D_08AEFDC0;
extern int D_08AEFDC4;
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
int MovieAudio_ThreadMain(unsigned int argc, X **argp)
{
    MovieAudio *c = (*argp)->c;
    MovieSync_WaitAudioStart(c->f20);
    MovieSync_WaitVblank(c->f20);
    for (;;) {
        if (MovieAudio_IsEnd(c) && !MovieAudio_GetCount(c)) break;
        if (MovieAudio_GetCount(c) > 0) {
            MovieAudio_OutputCurrent(c);
            sceKernelWaitSema(c->sema, 1, 0);
            c->f14--;
            sceKernelSignalSema(c->sema, 1);
            D_08AEFDC0++;
        } else {
            D_08AEFDC4++;
            sceKernelDelayThread(1000);
        }
    }
    while (func_0899A090(0)) sceKernelDelayThread(1000);
    MovieSync_SetFlag(c->f20, 0x80);
    sceKernelExitThread(0);
    return 0;
}

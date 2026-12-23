typedef struct Strm { int sema; char pad4[0x1C - 4]; int queued; char pad20[0x3C - 0x20]; int thread; } Strm;
typedef struct Arg { Strm *s; } Arg;
extern int D_08ADFD80;
extern int D_08ADFD84;
extern void MovieSync_WaitVideoStart(int);
extern void func_089967BC(int);
extern int MovieVideo_IsEnd(Strm *);
extern int MovieVideo_GetCount(Strm *);
extern int MovieVideo_IsPaused(Strm *);
extern int sceKernelDelayThread(unsigned int);
extern void MovieVideo_ClearPause(Strm *);
extern int MovieTime_CompareAv(Arg *);
extern void MovieVideo_SetMode(Strm *, int);
extern int MovieVideo_GetMode(Strm *);
extern void MovieVideo_ShowFrame(Strm *);
extern int sceKernelWaitSema(int, int, void *);
extern int sceKernelSignalSema(int, int);
extern void MovieSync_WaitVblank(int);
extern void Gfx_SwapBuffers(void);
extern void MovieSync_SetFlag(int, int);
extern int sceKernelExitThread(int);
int MovieVideo_ThreadMain(unsigned int argc, Arg **argv)
{
    Arg *a = *argv;
    Strm *s = a->s;
    MovieSync_WaitVideoStart(s->thread);
    func_089967BC(1);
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
                D_08ADFD80++;
            }
        } else {
            D_08ADFD84++;
        }
        MovieSync_WaitVblank(s->thread);
    }
    MovieSync_WaitVblank(s->thread);
    Gfx_SwapBuffers();
    MovieSync_SetFlag(s->thread, 0x40);
    sceKernelExitThread(0);
    return 0;
}

#include "game/frame_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"
#include "game/movie_funcs.h"
#include "game/movie_globals.h"
#include "game/movie_playback.h"
#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_ring_globals.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_sync_globals.h"
#include "game/movie_time.h"
#include "game/movie_time_funcs.h"
#include "game/movie_time_globals.h"
#include "game/movie_video.h"
#include "game/movie_video_funcs.h"
#include "game/movie_video_globals.h"
#include "game/psp_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
long long func_0897EF9C(void *, long long, void *, long long);
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
extern void sceMpegFreeAvcEsBuf(void *, void *);
extern void sceMpegUnRegistStream(void *, void *);
extern void func_0897EA4C(int);
extern void sceMpegDelete(void *);
extern void sceMpegRingbufferDestruct(void *);
extern void sceMpegFinish(void);
extern int sceUtilityLoadModule(int);
extern int sceUtilityUnloadModule(int);
int sceKernelDelayThreadCB(int);
int sceMpegAvcDecodeFlush(void *);
int sceMpegRingbufferAvailableSize(void *);
int sceKernelCheckCallback(void);
long long func_0897EACC(void *, long long, int);
int sceMpegQueryStreamOffset(void *, void *, void *);
int sceMpegQueryStreamSize(void *, void *);
extern unsigned int D_08A2A168;
extern unsigned int D_08A2A16C;
extern int D_08ADFCC0;
extern int D_08ADFD00;
extern int D_08ADFD40;
extern const long long D_08A1D230;
extern const char D_08A1D240[1];
extern const char D_08A1D274[1];
extern const char D_08A1D278[1];
extern const char D_08A1D280[1];
extern const char D_08A1D298[1];
extern const char D_08A1D29C[1];
extern const char D_08A1D2AC[1];
extern const char D_08A1D2B8[1];
extern char _ctype_[];
int sceMpegInit(void);
int sceMpegRingbufferQueryMemSize(int);
int sceMpegQueryMemSize(int);
int sceMpegRingbufferConstruct(void *, int, void *, int, void *, void *);
int sceMpegCreate(void *, void *, int, void *, int, int, int);
int sceMpegAvcDecodeMode(void *, void *);
int func_0897E9C8(int, const char *, const char *);
void *sceMpegRegistStream(void *, int, int);
void *sceMpegMallocAvcEsBuf(void *);
int sceMpegInitAu(void *, void *, void *);
int sceMpegQueryAtracEsSize(void *, int *, int *);
int sceKernelCreateThread(const char *, void *, int, int, int, void *);
int sceKernelStartThread(int, int, void *);
int sceMpegAtracDecode(...);
int sceMpegGetAtracAu(...);
int sceMpegAvcDecodeStopYCbCr(...);
extern const float D_08A1D348[];
extern char D_08ADFDC0[];
extern const short D_08A1D354[];
extern const char D_08A1D360[1];
extern const char D_08A1D36C[1];
extern const char D_08A1D380[1];
int sceKernelCreateSema(const char *, int, int, int, void *);
int sceKernelCreateEventFlag(const char *, int, int, void *);
int sceMpegAvcQueryYCbCrSize(void *, int, int, int, int *);
int sceMpegAvcInitYCbCr(void *, int, int, int, void *);
void *sceGeEdramGetAddr(void);
int sceMpegRingbufferPut(void *, int, int);
void sceKernelDelayThread(int);
void sceKernelExitThread(int);
extern char D_08A21108[1];
}

int Movie_ReadSectors(void *buf, int sectors, void *arg2)
{
    int size = 0x800;

    int n = (int)func_0897EF9C((void *)g_MovieFile, sectors * size, buf, sectors * size);
    if (n < 0)
        return n;
    if (n % size)
        return -1;
    return n / size;
}

int Movie_Play(int p0)
{
    Frame_End();
    if (!(g_Sound == 0)) {
        Sound_SilenceStreams((Sound *)g_Sound);
    }
    memset((&g_MoviePlayback), 0, 0x8);
    Movie_Init((const char *)p0);
    Movie_Shutdown();
    Frame_Begin();
    return 0x1;
}

int Movie_Shutdown(void)
{
    if (g_MovieHasAudio == 1) {
        sceKernelWaitThreadEnd(g_MovieAudioThread, 0);
    }
    sceKernelWaitThreadEnd(g_MovieVideoThread, 0);
    sceKernelWaitThreadEnd(g_MovieReadThread, 0);
    if (g_MovieHasAudio == 1) {
        sceKernelDeleteThread(g_MovieAudioThread);
    }
    sceKernelDeleteThread(g_MovieVideoThread);
    sceKernelDeleteThread(g_MovieReadThread);
    if (g_MovieRing) {
        MovieRing_Release(g_MovieRing);
        Heap_FreeOrFail(Heap_Get(3), g_MovieRing);
        g_MovieRing = 0;
    }
    if (g_MovieTime) {
        MovieTime_Release(g_MovieTime);
        Heap_FreeOrFail(Heap_Get(3), g_MovieTime);
        g_MovieTime = 0;
    }
    if (g_MovieAudio) {
        MovieAudio_Release((MovieAudio *)g_MovieAudio);
        Heap_FreeOrFail(Heap_Get(3), g_MovieAudio);
        g_MovieAudio = 0;
    }
    if (g_MovieVideo) {
        MovieVideo_Release((MovieVideo *)g_MovieVideo);
        Heap_FreeOrFail(Heap_Get(3), g_MovieVideo);
        g_MovieVideo = 0;
    }
    if (g_MovieSync) {
        MovieSync_Release((Sync *)g_MovieSync);
        Heap_FreeOrFail(Heap_Get(3), g_MovieSync);
        g_MovieSync = 0;
    }
    if (g_MovieAccessUnits) {
        Heap_FreeOrFail(Heap_Get(3), g_MovieAccessUnits);
        g_MovieAccessUnits = 0;
    }
    if (g_MovieHasAudio == 1) {
        if (g_MovieAtracEsBuffer) {
            Heap_FreeOrFail(Heap_Get(3), g_MovieAtracEsBuffer);
            g_MovieAtracEsBuffer = 0;
        }
    }
    if (g_MovieAvcEsBuffer) {
        sceMpegFreeAvcEsBuf(&g_MovieMpeg, g_MovieAvcEsBuffer);
    }
    if (g_MovieStreams[0]) {
        sceMpegUnRegistStream(&g_MovieMpeg, g_MovieStreams[0]);
    }
    if (g_MovieHasAudio == 1 && g_MovieStreams[1]) {
        sceMpegUnRegistStream(&g_MovieMpeg, g_MovieStreams[1]);
    }
    if (g_MovieInitFlags & 8) {
        func_0897EA4C(g_MovieFile);
    }
    if (g_MovieInitFlags & 4) {
        sceMpegDelete((&g_MovieMpeg));
    }
    if (g_MovieInitFlags & 2) {
        sceMpegRingbufferDestruct(&g_MovieMpegRing);
    }
    if (g_MovieInitFlags & 1) {
        sceMpegFinish();
    }
    if (g_MovieMpegWork) {
        Heap_FreeOrFail(Heap_Get(3), g_MovieMpegWork);
        g_MovieMpegWork = 0;
    }
    if (g_MovieRingBuffer) {
        Heap_FreeOrFail(Heap_Get(3), g_MovieRingBuffer);
        g_MovieRingBuffer = 0;
    }
    Movie_UnloadModules();
    return 0;
}

int Movie_LoadModules(void)
{
    int r0 = sceUtilityLoadModule(0x303);
    if (r0 >= 0) {
        return 0;
    }
    return -1;
}

int Movie_UnloadModules(void)
{
    int r0 = sceUtilityUnloadModule(0x303);
    if (r0 >= 0) {
        return 0;
    }
    return -1;
}

int Movie_CheckBuffered(int *a, int b, int c)
{
    int r;
    if (g_MovieHasAudio == 1) {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)a[0]) && !MovieAudio_GetFreeCount((MovieAudio *)a[1]) &&
                MovieRing_IsFull((MovieRing *)b)) ||
            Movie_CheckReadDone((void *)c) == 1) {
            MovieSync_StartVideo((MovieSync *)c);
            MovieSync_StartAudio((MovieSync *)c);
            r = 1;
        } else {
            r = -1;
        }
    } else {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)a[0]) && MovieRing_IsFull((MovieRing *)b)) ||
            Movie_CheckReadDone((void *)c) == 1) {
            MovieSync_StartVideo((MovieSync *)c);
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}

int Movie_CheckReadDone(void *a)
{
    int st;
    MovieSync_GetFlags((MovieSync *)a, &st);
    if (st & 0x20)
        return 1;
    return -1;
}

int Movie_CheckEndFlag(int p0)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)p0, (&l0));
    if ((l0 & 0x800) == 0) {
        return 0;
    }
    return -1;
}

int Movie_RaiseAllFlags(void *arg0)
{
    MovieSync_RaiseAll((MovieSync *)arg0);
    return 0;
}

int Movie_FlushVideo(void *mpeg, void *ring, void *au, void *file, void *video, void *flag, unsigned char skip)
{
    int ret = 0;
    while (MovieRing_IsFull((MovieRing *)file) != 1) {
        ret = Movie_CheckEndFlag((int)flag);
        if (ret)
            goto fail;
        sceKernelDelayThreadCB(1000);
    }
    for (;;) {
        if (D_08A2A160 != 1) {
            D_08A2A160 = Movie_CheckBuffered((int *)video, (int)file, (int)flag);
        } else if (skip) {
            sceMpegAvcDecodeFlush(mpeg);
            Movie_RaiseAllFlags(flag);
            goto end;
        } else {
            Movie_ReadPad();
            if (g_MoviePlayback.skipping && g_MoviePlayback.fadeFrame >= 6) {
                sceMpegAvcDecodeFlush(mpeg);
                Movie_RaiseAllFlags(flag);
                goto end;
            }
        }
        if (MovieRing_IsReadEnd((MovieRing *)file) == 1 && sceMpegRingbufferAvailableSize(ring) == 0x3C0) {
            MovieSync_SetFlag((MovieSync *)flag, 0x20);
            for (;;) {
                ret = Movie_StopVideo((unsigned int)mpeg, (unsigned int *)video);
                if (ret < 0)
                    goto fail;
                if (ret == 0)
                    goto end;
                MovieSync_WaitVblank(flag);
            }
        }
        ret = Movie_CheckEndFlag((int)flag);
        if (ret)
            goto fail;
        if (g_MovieHasAudio == 1) {
            ret = Movie_DecodeAudio((unsigned int)mpeg, (int)au, (int)video, g_MovieAudioFirst);
            if (ret >= 0)
                g_MovieAudioFirst = 0;
            else if (ret != (int)0x80618001)
                goto fail;
        }
        ret = Movie_DecodeVideo(mpeg, au, (MovieTime *)video);
        if (ret != (int)0x80618001 && ret < 0)
            goto fail;
        MovieSync_WaitVblank(flag);
        sceKernelCheckCallback();
    }
fail:
    Movie_RaiseAllFlags(flag);
end:
    return ret;
}

int Movie_QueryStream(void *mpeg, int p1, int *size, int *offset)
{
    char buf[0x800];
    int r = 0;
    if (func_0897EACC((void *)g_MovieFile, 0LL, 0) < 0LL)
        r = -1;
    if (r != -1) {
        if ((int)func_0897EF9C((void *)g_MovieFile, 0x800, buf, 0x800) < 0x800)
            r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamOffset(mpeg, buf, offset) != 0)
            r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamSize(buf, size) != 0)
            r = -1;
    }
    if (r != -1) {
        if (func_0897EACC((void *)g_MovieFile, 0LL, 0) < 0LL)
            r = -1;
    }
    return r;
}

typedef struct SceCtrlData {
    unsigned int TimeStamp;
    unsigned int Buttons;
    unsigned char Lx;
    unsigned char Ly;
    unsigned char Rsrv[6];
} SceCtrlData;

extern "C" {
int sceCtrlReadBufferPositive(SceCtrlData *, int);
}

int Movie_ReadPad(void)
{
    SceCtrlData pad;
    D_08A2A168 = D_08A2A16C;
    sceCtrlReadBufferPositive(&pad, 1);
    D_08A2A16C = pad.Buttons;
    if (g_MoviePlayback.skipping == 0) {
        if ((D_08A2A16C & ~D_08A2A168) & 8) {
            g_MoviePlayback.skipping = 1;
            g_MoviePlayback.fadeFrame = 0;
        }
    }
    return 0;
}

struct Mode {
    int f0, pixelMode;
};

extern "C" {
extern Mode D_08ADFD44;
}

int Movie_Init(const char *name)
{
    int first, esSize, outSize, start;
    char path[0x100];
    char upper[0x40];
    char *p;
    void *auset, *state, *frames, *audio, *file, *video;
    int ringSize, memSize, ret;
    if (Movie_LoadModules() < 0)
        goto fail;
    if (sceMpegInit())
        goto fail;
    g_MovieInitFlags |= 1;
    ringSize = sceMpegRingbufferQueryMemSize(0x3C0);
    if (ringSize < 0)
        goto fail;
    memSize = sceMpegQueryMemSize(0);
    if (memSize < 0)
        goto fail;
    if (!(g_MovieRingBuffer = Heap_NewOrFail(Heap_Get(3), ringSize, 2, 0x10, D_08A1D240, 0x9D)))
        goto fail;
    if (!(g_MovieMpegWork = Heap_NewOrFail(Heap_Get(3), memSize, 2, 0x10, D_08A1D240, 0x9D)))
        goto fail;
    if (sceMpegRingbufferConstruct(
            &g_MovieMpegRing, 0x3C0, g_MovieRingBuffer, ringSize, (void *)Movie_ReadSectors, &D_08ADFD40))
        goto fail;
    g_MovieInitFlags |= 2;
    if (sceMpegCreate(&g_MovieMpeg, g_MovieMpegWork, memSize, &g_MovieMpegRing, 0x200, 0, 0))
        goto fail;
    g_MovieInitFlags |= 4;
    D_08ADFD44.f0 = -1;
    D_08ADFD44.pixelMode = 3;
    sceMpegAvcDecodeMode(&g_MovieMpeg, &D_08ADFD44);
    memset(path, 0, sizeof(path));
    memset(upper, 0, sizeof(upper));
    sprintf(upper, D_08A1D274, name);
    for (p = upper; *p; p++)
        *p = ((_ctype_ + 1)[*p] & 2 ? *p - 0x20 : *p);
    sprintf(path, D_08A1D278, D_08A1D280, upper);
    if (!(g_MovieFile = func_0897E9C8(0, path, D_08A1D298)))
        goto fail;
    g_MovieInitFlags |= 8;
    if (Movie_QueryStream(&g_MovieMpeg, (int)&D_08ADFD40, &first, &start))
        goto fail;
    if (!(g_MovieStreams[0] = sceMpegRegistStream(&g_MovieMpeg, 0, 0)))
        goto fail;
    if (g_MovieHasAudio == 1) {
        if (!(g_MovieStreams[1] = sceMpegRegistStream(&g_MovieMpeg, 1, 0)))
            goto fail;
    }
    g_MovieAvcEsBuffer = sceMpegMallocAvcEsBuf(&g_MovieMpeg);
    if (!g_MovieAvcEsBuffer)
        goto fail;
    if (sceMpegInitAu(&g_MovieMpeg, g_MovieAvcEsBuffer, &D_08ADFCC0))
        goto fail;
    if (g_MovieHasAudio == 1) {
        if (sceMpegQueryAtracEsSize(&g_MovieMpeg, &esSize, &outSize))
            goto fail;
        g_MovieAtracEsBuffer = Heap_NewOrFail(Heap_Get(3), esSize, 2, 0x40, D_08A1D240, 0x9D);
        if (!g_MovieAtracEsBuffer)
            goto fail;
        if (sceMpegInitAu(&g_MovieMpeg, g_MovieAtracEsBuffer, &D_08ADFD00))
            goto fail;
    }
    auset = g_MovieAccessUnits = Heap_NewOrFail(Heap_Get(3), 0x10, 2, 0x10, D_08A1D240, 0x9D);
    if (!auset)
        goto fail;
    MovieVideo_SetSize(
        (MovieVideo *)auset, (int)g_MovieStreams[0], (int)&D_08ADFCC0, (int)g_MovieStreams[1], (int)&D_08ADFD00);
    state = g_MovieSync = (MovieSync *)Heap_NewOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1D240, 0x9D);
    if (!state)
        goto fail;
    MovieSync_Init((MovieSync *)state);
    frames = g_MovieVideo = (MovieVideo *)Heap_NewOrFail(Heap_Get(3), 0x40, 2, 0x10, D_08A1D240, 0x9D);
    if (!frames)
        goto fail;
    if (Movie_InitFrameBuffer((MovieVideo *)frames, &g_MovieMpeg, 4, D_08ADFD44.pixelMode, (int)g_MovieSync) < 0)
        goto fail;
    if (g_MovieHasAudio == 1) {
        audio = g_MovieAudio = (MovieAudio *)Heap_NewOrFail(Heap_Get(3), 0x28, 2, 0x10, D_08A1D240, 0x9D);
        if (!audio)
            goto fail;
        if (MovieAudio_Init((MovieAudio *)audio, outSize, 4, (int)g_MovieSync) < 0)
            goto fail;
    }
    file = g_MovieRing = (MovieRing *)Heap_NewOrFail(Heap_Get(3), 0x10, 2, 0x10, D_08A1D240, 0x9D);
    if (!file)
        goto fail;
    if (MovieRing_Setup((MovieRing *)file, (int)&g_MovieMpegRing, (int)g_MovieSync) < 0)
        goto fail;
    video = g_MovieTime = (MovieTime *)Heap_NewOrFail(Heap_Get(3), 0x20, 2, 0x10, D_08A1D240, 0x9D);
    if (!video)
        goto fail;
    if (MovieTime_Init((MovieTime *)video, (int)g_MovieVideo, (int)g_MovieAudio, 6) < 0)
        goto fail;
    g_MovieVideoThread = sceKernelCreateThread(D_08A1D29C, (void *)MovieVideo_ThreadMain, 0x3F, 0x1000, 0, 0);
    g_MovieReadThread = sceKernelCreateThread(D_08A1D2AC, (void *)Movie_FillRing, 0x41, 0x800, 0, 0);
    if (g_MovieHasAudio == 1)
        g_MovieAudioThread = sceKernelCreateThread(D_08A1D2B8, (void *)MovieAudio_ThreadMain, 0x3D, 0x800, 0, 0);
    if (func_0897EACC((void *)g_MovieFile, start, 0) < D_08A1D230)
        goto fail;
    if (g_MovieHasAudio == 1)
        MovieAudio_Reset((MovieAudio *)g_MovieAudio);
    MovieVideo_Reset((MovieVideo *)g_MovieVideo);
    MovieRing_SetFile((MovieRing *)g_MovieRing, first);
    MovieTime_Reset((MovieTime *)g_MovieTime);
    MovieSync_Clear((MovieSync *)g_MovieSync);
    if (g_MovieHasAudio == 1)
        sceKernelStartThread(g_MovieAudioThread, 4, &g_MovieTime);
    sceKernelStartThread(g_MovieVideoThread, 4, &g_MovieTime);
    sceKernelStartThread(g_MovieReadThread, 4, &g_MovieRing);
    g_MovieAudioFirst = 1;
    D_08A2A160 = -1;
    ret =
        Movie_FlushVideo(&g_MovieMpeg, &g_MovieMpegRing, g_MovieAccessUnits, g_MovieRing, g_MovieTime, g_MovieSync, 0);
    if (ret == 0) {
        if (g_MovieHasAudio == 1)
            sceKernelWaitThreadEnd(g_MovieAudioThread, 0);
        sceKernelWaitThreadEnd(g_MovieVideoThread, 0);
        sceKernelWaitThreadEnd(g_MovieReadThread, 0);
    } else if (ret < 0)
        goto fail;
    return 0;
fail:
    return -1;
}

int Movie_DecodeAudio(unsigned int param_1, int param_2, int param_3, int param_4)
{
    int iVar1;
    unsigned char auStack_20[4];
    unsigned int local_1c;

    iVar1 = MovieAudio_GetFreeCount((MovieAudio *)(*(unsigned int *)(param_3 + 4)));
    if (iVar1 == 0) {
        iVar1 = 1;
    } else {
        iVar1 =
            sceMpegGetAtracAu(param_1, *(unsigned int *)(param_2 + 8), *(unsigned int *)(param_2 + 0xc), auStack_20);
        if (iVar1 == 0) {
            MovieAudio_GetWriteBuffer((void *)(*(unsigned int *)(param_3 + 4)), &local_1c);
            iVar1 = sceMpegAtracDecode(param_1, *(unsigned int *)(param_2 + 0xc), local_1c, param_4);
            if (iVar1 == 0) {
                MovieAudio_SetTime(*(unsigned int *)(param_3 + 4), *(unsigned int *)(*(int *)(param_2 + 0xc) + 4));
                iVar1 = 0;
                if (param_4 == 0) {
                    MovieAudio_Push((unsigned int *)(*(unsigned int *)(param_3 + 4)));
                    iVar1 = 0;
                }
            }
        }
    }
    return iVar1;
}

typedef struct Au {
    int f0;
    int pts;
} Au;

typedef struct Stream {
    void *stream;
    Au *au;
} Stream;

typedef struct Detail {
    int f0;
    int f4;
    int w;
    int h;
    int f10[12];
} Detail;

extern "C" {
int sceMpegGetAvcAu(void *mpeg, void *a, Au *au, int *attr);
int sceMpegAvcDecodeYCbCr(void *mpeg, Au *au, int *buf, int *init);
int sceMpegAvcDecodeDetail(void *mpeg, Detail *d);
}

int Movie_DecodeVideo(void *mpeg, void *st, MovieTime *movieTime)
{
    int buf;
    int x;
    int init;
    int attr;
    Detail d;
    int r;
    if (MovieVideo_GetFreeCount((MovieVideo *)movieTime->video) == 0) {
        r = 1;
    } else if ((r = sceMpegGetAvcAu(mpeg, ((Stream *)st)->stream, ((Stream *)st)->au, &attr)) == 0) {
        MovieVideo_GetWriteBuffer((void *)movieTime->video, (unsigned int *)&buf);
        g_MovieDecodeTarget = buf;
        r = sceMpegAvcDecodeYCbCr(mpeg, ((Stream *)st)->au, &g_MovieDecodeTarget, &init);
        if (r == 0) {
            if (init != 0) {
                r = sceMpegAvcDecodeDetail(mpeg, &d);
                if (r != 0)
                    goto end;
            }
            MovieVideo_SetWindow((MovieVideo *)movieTime->video, d.w, d.h);
            MovieTime_Push(movieTime, ((Stream *)st)->au->pts);
            r = 0;
            if (init == 1) {
                MovieTime_Pop(movieTime, (unsigned int *)&x);
                MovieVideo_SetTime((MovieVideo *)movieTime->video, x);
                MovieVideo_Push((void *)movieTime->video);
                r = 0;
            }
        }
    }
end:
    return r;
}

int Movie_StopVideo(unsigned int param_1, unsigned int *param_2)
{
    int iVar1;
    unsigned int local_20;
    unsigned int local_1c;
    volatile int local_18;
    iVar1 = MovieVideo_GetFreeCount((MovieVideo *)*param_2);
    if (!iVar1) {
        iVar1 = 1;
    } else {
        MovieVideo_GetWriteBuffer((void *)*param_2, &local_20);
        g_MovieDecodeTarget = local_20;
        iVar1 = sceMpegAvcDecodeStopYCbCr(param_1, &g_MovieDecodeTarget, &local_18);
        if ((iVar1 == 0) && ((iVar1 = 0, local_18 > 0))) {
            MovieTime_Pop((MovieTime *)param_2, &local_1c);
            MovieVideo_SetTime((MovieVideo *)*param_2, local_1c);
            MovieVideo_Push((void *)*param_2);
            iVar1 = 0;
        }
    }
    return iVar1;
}

struct AvcCscInfo {
    int x, y, w, h;
    int pad[4];
};

extern "C" {
int sceMpegAvcCsc(void *, void *, AvcCscInfo *, int, void *);
}

template <class T> static inline T Clamp(const T &v, const T &lo, const T &hi)
{
    T x = v, l = lo, h = hi, r = l;
    if (x >= l) {
        r = x;
        r = h < r ? h : r;
    }
    return r;
}

static inline int ClampFloatToInt(const float &v, const int &lo, const int &hi)
{
    int h = hi, l = lo, x = (int)v, r = l;
    if (x >= l) {
        r = x;
        r = h < r ? h : r;
    }
    return r;
}

int Movie_ConvertFrame(MovieVideo *self, void *src)
{
    float scale = D_08A1D348[self->scale];
    const float half = 0.5f;
    int ret;
    AvcCscInfo rect;
    int ox = (int)(240.0f - scale * 480.0f * half);
    void *buf = self->frameBuffer;
    float h = 272.0f * scale;
    int oy = (int)(136.0f - half * h);
    rect.x = 0;
    rect.y = 0;
    MovieVideo_GetWindow(self, &rect.w, &rect.h);
    ret = sceMpegAvcCsc(self->mpeg, src, &rect, 0x200, buf);
    if (ret != 0) {
        ret = -1;
    } else {
        sceGuStart(0, D_08ADFDC0, 0x10000);
        sceGuClear(7);
        sceGuEnable(9);
        sceGuSetStatus(0x15, 0);
        switch (self->pixelFormat) {
        case 0:
            sceGuTexMode(0, 0, 0, 0);
            break;
        case 3:
            sceGuTexMode(3, 0, 0, 0);
            break;
        case 1:
            sceGuTexMode(1, 0, 0, 0);
            break;
        case 2:
            sceGuTexMode(2, 0, 0, 0);
            break;
        }
        sceGuTexImage(0, 0x200, 0x200, 0x200, buf);
        sceGuBlendFunc(0, 10, 10, -1, 0);
        sceGuEnable(4);
        sceGuColor(-1);
        int i = 0;
        do {
            sceGuSpriteMode(0x80, 0x110, (int)(scale * 128.0f), (int)h);
            sceGuDrawSprite((int)(ox + (i * 0x200 / 4) * scale), oy, 0, i * 0x200 / 4, 0, 0, 0);
            i++;
        } while (i < 4);
        sceGuSetStatus(0x15, 1);
        sceGuFinish();
        sceGuSync(0, 0);
        if ((*(bool *)&g_MoviePlayback.skipping)) {
            sceGuStart(0, D_08ADFDC0, 0x10000);
            sceGuBlendFunc(0, 2, 3, 0, 0);
            sceGuEnable(4);
            sceGuDisable(9);
            sceGuColor(ClampFloatToInt(Clamp(g_MoviePlayback.fadeFrame / 5.0f, 0.0f, 1.0f) * 255.0f, 0, 255) << 24);
            sceGuDrawArray(6, (void *)0x800100, 2, 0, D_08A1D354);
            sceGuEnable(9);
            sceGuFinish();
            sceGuSync(0, 0);
            g_MoviePlayback.fadeFrame++;
        }
    }
    return ret;
}

int Movie_InitFrameBuffer(MovieVideo *movieVideo, void *mpeg, int count, int format, int e)
{
    int ret = 0, i, size;
    char *base;
    movieVideo->frames = (void *)(0);
    movieVideo->times = (void *)(0);
    movieVideo->mpeg = (void *)(mpeg);
    movieVideo->frameCount = count;
    movieVideo->thread = e;
    movieVideo->sema = sceKernelCreateSema(D_08A1D360, 0, 1, 1, 0);
    movieVideo->event = sceKernelCreateEventFlag(D_08A1D36C, 0x200, 0, 0);
    movieVideo->frames =
        (void *)((void **)Heap_NewOrFail(Heap_Get(3), movieVideo->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void **)movieVideo->frames)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieVideo->frameCount; i++)
        ((void **)movieVideo->frames)[i] = 0;
    ret = sceMpegAvcQueryYCbCrSize(((void *)movieVideo->mpeg), 1, 480, 272, &size);
    if (ret)
        goto fail;
    for (i = 0; i < movieVideo->frameCount; i++) {
        ((void **)movieVideo->frames)[i] = Heap_NewOrFail(Heap_Get(3), size, 2, 0x40, D_08A1D380, 0x9D);
        if (!((void **)movieVideo->frames)[i]) {
            ret = -1;
            goto fail;
        }
    }
    for (i = 0; i < movieVideo->frameCount; i++) {
        ret = sceMpegAvcInitYCbCr(((void *)movieVideo->mpeg), 1, 480, 272, ((void **)movieVideo->frames)[i]);
        if (ret)
            goto fail;
    }
    movieVideo->times = (void *)(Heap_NewOrFail(Heap_Get(3), movieVideo->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void *)movieVideo->times)) {
        ret = -1;
        goto fail;
    }
    base = (char *)sceGeEdramGetAddr();
    movieVideo->pixelFormat = format;
    if (MovieVideo_ClearWindow(movieVideo)) {
        ret = -1;
        goto fail;
    }
    if (movieVideo->pixelFormat == 3)
        base += 0x154000;
    else
        base += 0xCC000;
    movieVideo->frameBuffer = (void *)(base);
    goto end;
fail:
    if (((void **)movieVideo->frames)) {
        for (i = 0; i < movieVideo->frameCount; i++) {
            if (((void **)movieVideo->frames)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames)[i]);
                ((void **)movieVideo->frames)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames));
        movieVideo->frames = (void *)(0);
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieVideo->times));
        movieVideo->times = (void *)(0);
    }
end:
    return ret;
}

void Movie_RingFree(MovieRing *movieRing)
{
    sceMpegRingbufferAvailableSize(movieRing->ring);
}

typedef struct Packet {
    char data[0x800];
} Packet;

int Movie_FillRing(int argc, MovieRing **argp)
{
    int size = 0;
    MovieRing *movieRing = *argp;
    int pos = 0;
    while (1) {
        MovieRing_UpdateState(movieRing);
        if (MovieRing_GetState(movieRing) == 3)
            break;
        size = sceMpegRingbufferAvailableSize(movieRing->ring);
        if (MovieRing_GetState(movieRing) == 1) {
            size = sceMpegRingbufferPut(movieRing->ring, 0x20, size);
            if (size < 0) {
                MovieRing_SetState(movieRing, 2);
                MovieRing_SetEndFlags(movieRing);
                size = 0;
            }
            pos += (int)((Packet *)0 + size);
            size = movieRing->packetCount;
        } else {
            size = movieRing->packetCount;
        }
        if (pos == size && MovieRing_GetState(movieRing) == 1) {
            MovieRing_SetState(movieRing, 3);
            MovieRing_SetReadEnd(movieRing);
            break;
        }
        sceKernelDelayThread(100);
    }
    sceKernelExitThread(0);
    return 0;
}

typedef struct O {
    char pad[0x4C];
    unsigned char done;
} O;

void Movie_StartDemo(void *o)
{
    if (!((O *)o)->done) {
        char buf[0x80];
        int v = g_GameState.demoId;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, D_08A21108, v);
        Movie_Play((int)buf);
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        ((O *)o)->done = 1;
    }
}

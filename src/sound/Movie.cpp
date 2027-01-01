#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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
#include "game/force_inline.h"
#include "game/gu.h"
#include "game/vram.h"
#include "game/movie_sync.h"
#include "game/movie_stream_pair.h"
#ifdef CCC_PORT
#include "label.h"
#endif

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
extern unsigned int g_MoviePrevButtons;
extern unsigned int g_MovieButtons;
extern int g_MovieAvcAu;
extern int g_MovieAtracAu;
extern int D_08ADFD40;
extern const long long D_08A1D230;
extern const char D_08A1D298[UNSIZED];
extern char _ctype_[];
int sceMpegInit(void);
int sceMpegRingbufferQueryMemSize(int);
int sceMpegQueryMemSize(int);
int sceMpegRingbufferConstruct(void *, int, void *, int, void *, void *);
int sceMpegCreate(void *, void *, int, void *, int, int, int);
int sceMpegAvcDecodeMode(void *, void *);
int func_0897E9C8(Addr, const char *, const char *);
void *sceMpegRegistStream(void *, int, int);
void *sceMpegMallocAvcEsBuf(void *);
int sceMpegInitAu(void *, void *, void *);
int sceMpegQueryAtracEsSize(void *, int *, int *);
int sceKernelCreateThread(const char *, void *, int, int, int, void *);
int sceKernelStartThread(int, int, void *);
int sceMpegAtracDecode(UAddr, UAddr, UAddr, int);
int sceMpegGetAtracAu(UAddr, UAddr, UAddr, void *);
int sceMpegAvcDecodeStopYCbCr(UAddr, void *, volatile int *);
extern const float D_08A1D348[];
extern char g_MovieGeList[];
extern const short D_08A1D354[];
int sceKernelCreateSema(const char *, int, int, int, void *);
int sceKernelCreateEventFlag(const char *, int, int, void *);
int sceMpegAvcQueryYCbCrSize(void *, int, int, int, int *);
int sceMpegAvcInitYCbCr(void *, int, int, int, void *);
int sceMpegRingbufferPut(void *, int, int);
void sceKernelDelayThread(int);
int sceKernelExitThread(int);
}

int Movie_ReadSectors(void *buf, int sectors, void *arg2)
{
    int size = 0x800;

    int readSize = (int)func_0897EF9C((void *)AS_POINTER(g_MovieFile), sectors * size, buf, sectors * size);
    if (readSize < 0)
        return readSize;
    if (readSize % size)
        return -1;
    return readSize / size;
}

int Movie_Play(Addr name)
{
    Frame_End();
    if (!(g_Sound == 0)) {
        Sound_SilenceStreams((Sound *)g_Sound);
    }
    memset(&g_MoviePlayback, 0, 0x8);
    Movie_Init((const char *)name);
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
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieRing);
        g_MovieRing = 0;
    }
    if (g_MovieTime) {
        MovieTime_Release(g_MovieTime);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieTime);
        g_MovieTime = 0;
    }
    if (g_MovieAudio) {
        MovieAudio_Release((MovieAudio *)g_MovieAudio);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieAudio);
        g_MovieAudio = 0;
    }
    if (g_MovieVideo) {
        MovieVideo_Release((MovieVideo *)g_MovieVideo);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieVideo);
        g_MovieVideo = 0;
    }
    if (g_MovieSync) {
        MovieSync_Release((Sync *)g_MovieSync);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieSync);
        g_MovieSync = 0;
    }
    if (g_MovieAccessUnits) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieAccessUnits);
        g_MovieAccessUnits = 0;
    }
    if (g_MovieHasAudio == 1) {
        if (g_MovieAtracEsBuffer) {
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieAtracEsBuffer);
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
    if (g_MovieInitFlags & MOVIE_INIT_FILE) {
        func_0897EA4C(g_MovieFile);
    }
    if (g_MovieInitFlags & MOVIE_INIT_DECODER) {
        sceMpegDelete(&g_MovieMpeg);
    }
    if (g_MovieInitFlags & MOVIE_INIT_RING) {
        sceMpegRingbufferDestruct(&g_MovieMpegRing);
    }
    if (g_MovieInitFlags & MOVIE_INIT_MPEG) {
        sceMpegFinish();
    }
    if (g_MovieMpegWork) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieMpegWork);
        g_MovieMpegWork = 0;
    }
    if (g_MovieRingBuffer) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieRingBuffer);
        g_MovieRingBuffer = 0;
    }
    Movie_UnloadModules();
    return 0;
}

enum {
    BUTTON_START = 0x8,
    AV_MPEG_MODULE = 0x303,
    RING_PACKETS = 0x3C0,
    MPEG_ERROR_NO_DATA = (int)0x80618001
};

int Movie_LoadModules(void)
{
    int result = sceUtilityLoadModule(AV_MPEG_MODULE);
    if (result >= 0) {
        return 0;
    }
    return -1;
}

int Movie_UnloadModules(void)
{
    int result = sceUtilityUnloadModule(AV_MPEG_MODULE);
    if (result >= 0) {
        return 0;
    }
    return -1;
}

int Movie_CheckBuffered(int *time, Addr ring, Addr sync)
{
    int result;
    if (g_MovieHasAudio == 1) {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)AS_POINTER(time[0])) &&
                !MovieAudio_GetFreeCount((MovieAudio *)AS_POINTER(time[1])) && MovieRing_IsFull((MovieRing *)ring)) ||
            Movie_CheckReadDone((void *)sync) == 1) {
            MovieSync_StartVideo((MovieSync *)sync);
            MovieSync_StartAudio((MovieSync *)sync);
            result = 1;
        } else {
            result = -1;
        }
    } else {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)AS_POINTER(time[0])) && MovieRing_IsFull((MovieRing *)ring)) ||
            Movie_CheckReadDone((void *)sync) == 1) {
            MovieSync_StartVideo((MovieSync *)sync);
            result = 1;
        } else {
            result = -1;
        }
    }
    return result;
}

int Movie_CheckReadDone(void *sync)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)sync, &flags);
    if (flags & MOVIE_FLAG_STREAM_END)
        return 1;
    return -1;
}

int Movie_CheckEndFlag(Addr sync)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)sync, &flags);
    if ((flags & MOVIE_FLAG_ERROR) == 0) {
        return 0;
    }
    return -1;
}

int Movie_RaiseAllFlags(void *sync)
{
    MovieSync_RaiseAll((MovieSync *)sync);
    return 0;
}

int Movie_DecodeLoop(
    void *mpeg, void *mpegRing, void *streams, void *movieRing, void *movieTime, void *sync, unsigned char skip)
{
    int ret = 0;
    while (MovieRing_IsFull((MovieRing *)movieRing) != 1) {
        ret = Movie_CheckEndFlag((Addr)sync);
        if (ret)
            goto fail;
        sceKernelDelayThreadCB(1000);
    }
    for (;;) {
        if (g_MovieBuffered != 1) {
            g_MovieBuffered = Movie_CheckBuffered((int *)movieTime, (Addr)movieRing, (Addr)sync);
        } else if (skip) {
            sceMpegAvcDecodeFlush(mpeg);
            Movie_RaiseAllFlags(sync);
            goto end;
        } else {
            Movie_ReadPad();
            if (g_MoviePlayback.skipping && g_MoviePlayback.fadeFrame >= 6) {
                sceMpegAvcDecodeFlush(mpeg);
                Movie_RaiseAllFlags(sync);
                goto end;
            }
        }
        if (MovieRing_IsReadEnd((MovieRing *)movieRing) == 1 &&
            sceMpegRingbufferAvailableSize(mpegRing) == RING_PACKETS) {
            MovieSync_SetFlag((MovieSync *)sync, MOVIE_FLAG_STREAM_END);
            for (;;) {
                ret = Movie_StopVideo((UAddr)mpeg, (unsigned int *)movieTime);
                if (ret < 0)
                    goto fail;
                if (ret == 0)
                    goto end;
                MovieSync_WaitVblank(sync);
            }
        }
        ret = Movie_CheckEndFlag((Addr)sync);
        if (ret)
            goto fail;
        if (g_MovieHasAudio == 1) {
            ret = Movie_DecodeAudio((UAddr)mpeg, (Addr)streams, (Addr)movieTime, g_MovieAudioFirst);
            if (ret >= 0)
                g_MovieAudioFirst = 0;
            else if (ret != MPEG_ERROR_NO_DATA)
                goto fail;
        }
        ret = Movie_DecodeVideo(mpeg, streams, (MovieTime *)movieTime);
        if (ret != MPEG_ERROR_NO_DATA && ret < 0)
            goto fail;
        MovieSync_WaitVblank(sync);
        sceKernelCheckCallback();
    }
fail:
    Movie_RaiseAllFlags(sync);
end:
    return ret;
}

int Movie_QueryStream(void *mpeg, Addr p1, int *size, int *offset)
{
    char buf[0x800];
    int result = 0;
    if (func_0897EACC((void *)AS_POINTER(g_MovieFile), 0LL, 0) < 0LL)
        result = -1;
    if (result != -1) {
        if ((int)func_0897EF9C((void *)AS_POINTER(g_MovieFile), 0x800, buf, 0x800) < 0x800)
            result = -1;
    }
    if (result != -1) {
        if (sceMpegQueryStreamOffset(mpeg, buf, offset) != 0)
            result = -1;
    }
    if (result != -1) {
        if (sceMpegQueryStreamSize(buf, size) != 0)
            result = -1;
    }
    if (result != -1) {
        if (func_0897EACC((void *)AS_POINTER(g_MovieFile), 0LL, 0) < 0LL)
            result = -1;
    }
    return result;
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
    g_MoviePrevButtons = g_MovieButtons;
    sceCtrlReadBufferPositive(&pad, 1);
    g_MovieButtons = pad.Buttons;
    if (g_MoviePlayback.skipping == 0) {
        if ((g_MovieButtons & ~g_MoviePrevButtons) & BUTTON_START) {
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
extern Mode g_MovieAvcMode;
}

FORCE_INLINE void ToUpper(char *upper)
{
    for (char *cursor = upper; *cursor; cursor++)
        *cursor = ((_ctype_ + 1)[*cursor] & 2 ? *cursor - 0x20 : *cursor);
}

FORCE_INLINE void StartThreads()
{
    if (g_MovieHasAudio == 1)
        sceKernelStartThread(g_MovieAudioThread, 4, &g_MovieTime);
    sceKernelStartThread(g_MovieVideoThread, 4, &g_MovieTime);
    sceKernelStartThread(g_MovieReadThread, 4, &g_MovieRing);
}

FORCE_INLINE void CreateThreads()
{
    g_MovieVideoThread = sceKernelCreateThread("displayThread", (void *)MovieVideo_ThreadMain, 0x3F, 0x1000, 0, 0);
    g_MovieReadThread = sceKernelCreateThread("readThread", (void *)Movie_FillRing, 0x41, 0x800, 0, 0);
    if (g_MovieHasAudio == 1)
        g_MovieAudioThread = sceKernelCreateThread("soundThread", (void *)MovieAudio_ThreadMain, 0x3D, 0x800, 0, 0);
}

FORCE_INLINE void WaitForThreads()
{
    if (g_MovieHasAudio == 1)
        sceKernelWaitThreadEnd(g_MovieAudioThread, 0);
    sceKernelWaitThreadEnd(g_MovieVideoThread, 0);
    sceKernelWaitThreadEnd(g_MovieReadThread, 0);
}

FORCE_INLINE void ResetStream(int &streamSize)
{
    MovieVideo_Reset((MovieVideo *)g_MovieVideo);
    MovieRing_SetFile((MovieRing *)g_MovieRing, streamSize);
    MovieTime_Reset((MovieTime *)g_MovieTime);
    MovieSync_Clear((MovieSync *)g_MovieSync);
}

FORCE_INLINE void BuildPath(char (&path)[0x100], char (&upper)[0x40], const char *name)
{
    memset(path, 0, sizeof(path));
    memset(upper, 0, sizeof(upper));
    sprintf(upper, "%s", name);
    ToUpper(upper);
    sprintf(path, "%s%s", "disc0:/PSP_GAME/USRDIR/", upper);
}

FORCE_INLINE void SetPixelMode()
{
    g_MovieAvcMode.f0 = -1;
    g_MovieAvcMode.pixelMode = GU_FORMAT_8888;
    sceMpegAvcDecodeMode(&g_MovieMpeg, &g_MovieAvcMode);
}

int Movie_Init(const char *name)
{
    int streamSize, esSize, outSize, streamOffset;
    char path[0x100];
    char upper[0x40];
    void *accessUnits, *sync, *movieVideo, *audio, *ring, *movieTime;
    int ringSize, memSize, ret;
    if (Movie_LoadModules() < 0)
        goto fail;
    if (sceMpegInit())
        goto fail;
    g_MovieInitFlags |= MOVIE_INIT_MPEG;
    ringSize = sceMpegRingbufferQueryMemSize(RING_PACKETS);
    if (ringSize < 0)
        goto fail;
    memSize = sceMpegQueryMemSize(0);
    if (memSize < 0)
        goto fail;
    if (!(g_MovieRingBuffer = Heap_NewOrFail(Heap_Get(HEAP_GAME), ringSize, 2, 0x10, HEAP_FILE, 0x9D)))
        goto fail;
    if (!(g_MovieMpegWork = Heap_NewOrFail(Heap_Get(HEAP_GAME), memSize, 2, 0x10, HEAP_FILE, 0x9D)))
        goto fail;
    if (sceMpegRingbufferConstruct(
            &g_MovieMpegRing, RING_PACKETS, g_MovieRingBuffer, ringSize, (void *)Movie_ReadSectors, &D_08ADFD40))
        goto fail;
    g_MovieInitFlags |= MOVIE_INIT_RING;
    if (sceMpegCreate(&g_MovieMpeg, g_MovieMpegWork, memSize, &g_MovieMpegRing, 0x200, 0, 0))
        goto fail;
    g_MovieInitFlags |= MOVIE_INIT_DECODER;
    SetPixelMode();
    BuildPath(path, upper, name);
    if (!(g_MovieFile = func_0897E9C8(0, path, D_08A1D298)))
        goto fail;
    g_MovieInitFlags |= MOVIE_INIT_FILE;
    if (Movie_QueryStream(&g_MovieMpeg, (Addr)&D_08ADFD40, &streamSize, &streamOffset))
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
    if (sceMpegInitAu(&g_MovieMpeg, g_MovieAvcEsBuffer, &g_MovieAvcAu))
        goto fail;
    if (g_MovieHasAudio == 1) {
        if (sceMpegQueryAtracEsSize(&g_MovieMpeg, &esSize, &outSize))
            goto fail;
        g_MovieAtracEsBuffer = Heap_NewOrFail(Heap_Get(HEAP_GAME), esSize, 2, 0x40, HEAP_FILE, 0x9D);
        if (!g_MovieAtracEsBuffer)
            goto fail;
        if (sceMpegInitAu(&g_MovieMpeg, g_MovieAtracEsBuffer, &g_MovieAtracAu))
            goto fail;
    }
    accessUnits = g_MovieAccessUnits = Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x10, 2, 0x10, HEAP_FILE, 0x9D);
    if (!accessUnits)
        goto fail;
    MovieStreamPair_Init((MovieStreamPair *)accessUnits, g_MovieStreams[0], (MovieAu *)&g_MovieAvcAu, g_MovieStreams[1],
        (MovieAu *)&g_MovieAtracAu);
    sync = g_MovieSync = (MovieSync *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 8, 2, 0x10, HEAP_FILE, 0x9D);
    if (!sync)
        goto fail;
    MovieSync_Init((MovieSync *)sync);
    movieVideo = g_MovieVideo = (MovieVideo *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x40, 2, 0x10, HEAP_FILE, 0x9D);
    if (!movieVideo)
        goto fail;
    if (Movie_InitFrameBuffer((MovieVideo *)movieVideo, &g_MovieMpeg, 4, g_MovieAvcMode.pixelMode, (Addr)g_MovieSync) <
        0)
        goto fail;
    if (g_MovieHasAudio == 1) {
        audio = g_MovieAudio = (MovieAudio *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x28, 2, 0x10, HEAP_FILE, 0x9D);
        if (!audio)
            goto fail;
        if (MovieAudio_Init((MovieAudio *)audio, outSize, 4, (Addr)g_MovieSync) < 0)
            goto fail;
    }
    ring = g_MovieRing = (MovieRing *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x10, 2, 0x10, HEAP_FILE, 0x9D);
    if (!ring)
        goto fail;
    if (MovieRing_Setup((MovieRing *)ring, (Addr)&g_MovieMpegRing, (Addr)g_MovieSync) < 0)
        goto fail;
    movieTime = g_MovieTime = (MovieTime *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x20, 2, 0x10, HEAP_FILE, 0x9D);
    if (!movieTime)
        goto fail;
    if (MovieTime_Init((MovieTime *)movieTime, (Addr)g_MovieVideo, (Addr)g_MovieAudio, 6) < 0)
        goto fail;
    CreateThreads();
    if (func_0897EACC((void *)AS_POINTER(g_MovieFile), streamOffset, 0) < D_08A1D230)
        goto fail;
    if (g_MovieHasAudio == 1)
        MovieAudio_Reset((MovieAudio *)g_MovieAudio);
    ResetStream(streamSize);
    StartThreads();
    g_MovieAudioFirst = 1;
    g_MovieBuffered = -1;
    ret =
        Movie_DecodeLoop(&g_MovieMpeg, &g_MovieMpegRing, g_MovieAccessUnits, g_MovieRing, g_MovieTime, g_MovieSync, 0);
    if (ret == 0) {
        WaitForThreads();
    } else if (ret < 0)
        goto fail;
    return 0;
fail:
    return -1;
}

int Movie_DecodeAudio(UAddr mpeg, Addr stream, Addr time, int isFirst)
{
    int result;
    unsigned char attr[4];
    unsigned int buffer;

    result = MovieAudio_GetFreeCount((MovieAudio *)AS_POINTER(((MovieTime *)time)->audio));
    if (result == 0) {
        result = 1;
    } else {
        result = sceMpegGetAtracAu(
            mpeg, (UAddr)((MovieStreamPair *)stream)->audioStream, (UAddr)((MovieStreamPair *)stream)->audioAu, attr);
        if (result == 0) {
            MovieAudio_GetWriteBuffer((void *)AS_POINTER(((MovieTime *)time)->audio), &buffer);
            result = sceMpegAtracDecode(mpeg, (UAddr)((MovieStreamPair *)stream)->audioAu, buffer, isFirst);
            if (result == 0) {
                MovieAudio_SetTime(((MovieTime *)time)->audio, ((MovieStreamPair *)stream)->audioAu->pts);
                result = 0;
                if (isFirst == 0) {
                    MovieAudio_Push((unsigned int *)AS_POINTER(((MovieTime *)time)->audio));
                    result = 0;
                }
            }
        }
    }
    return result;
}

typedef struct Detail {
    int f0;
    int f4;
    int w;
    int h;
    int f10[12];
} Detail;

extern "C" {
int sceMpegGetAvcAu(void *mpeg, void *a, MovieAu *au, int *attr);
int sceMpegAvcDecodeYCbCr(void *mpeg, MovieAu *au, int *buf, int *init);
int sceMpegAvcDecodeDetail(void *mpeg, Detail *d);
}

int Movie_DecodeVideo(void *mpeg, void *stream, MovieTime *movieTime)
{
    int buf;
    int time;
    int init;
    int attr;
    Detail detail;
    int result;
    if (MovieVideo_GetFreeCount((MovieVideo *)AS_POINTER(movieTime->video)) == 0) {
        result = 1;
    } else if ((result = sceMpegGetAvcAu(mpeg, ((MovieStreamPair *)stream)->videoStream,
                    ((MovieStreamPair *)stream)->videoAu, &attr)) == 0) {
        MovieVideo_GetWriteBuffer((void *)AS_POINTER(movieTime->video), (unsigned int *)&buf);
        g_MovieDecodeTarget = buf;
        result = sceMpegAvcDecodeYCbCr(mpeg, ((MovieStreamPair *)stream)->videoAu, &g_MovieDecodeTarget, &init);
        if (result == 0) {
            if (init != 0) {
                result = sceMpegAvcDecodeDetail(mpeg, &detail);
                if (result != 0)
                    goto end;
            }
            MovieVideo_SetFrameSize((MovieVideo *)AS_POINTER(movieTime->video), detail.w, detail.h);
            MovieTime_Push(movieTime, ((MovieStreamPair *)stream)->videoAu->pts);
            result = 0;
            if (init == 1) {
                MovieTime_Pop(movieTime, (unsigned int *)&time);
                MovieVideo_SetTime((MovieVideo *)AS_POINTER(movieTime->video), time);
                MovieVideo_Push((void *)AS_POINTER(movieTime->video));
                result = 0;
            }
        }
    }
end:
    return result;
}

int Movie_StopVideo(UAddr mpeg, unsigned int *time)
{
    int result;
    unsigned int buffer;
    unsigned int pts;
    volatile int count;
    result = MovieVideo_GetFreeCount((MovieVideo *)AS_POINTER(*time));
    if (!result) {
        result = 1;
    } else {
        MovieVideo_GetWriteBuffer((void *)AS_POINTER(*time), &buffer);
        g_MovieDecodeTarget = buffer;
        result = sceMpegAvcDecodeStopYCbCr(mpeg, &g_MovieDecodeTarget, &count);
        if ((result == 0) && ((result = 0, count > 0))) {
            MovieTime_Pop((MovieTime *)time, &pts);
            MovieVideo_SetTime((MovieVideo *)AS_POINTER(*time), pts);
            MovieVideo_Push((void *)AS_POINTER(*time));
            result = 0;
        }
    }
    return result;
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

int Movie_ConvertFrame(MovieVideo *movieVideo, void *src)
{
    float scale = D_08A1D348[movieVideo->scale];
    const float half = 0.5f;
    int ret;
    AvcCscInfo rect;
    int originX = (int)(240.0f - scale * 480.0f * half);
    void *buf = movieVideo->frameBuffer;
    float h = 272.0f * scale;
    int originY = (int)(136.0f - half * h);
    rect.x = 0;
    rect.y = 0;
    MovieVideo_GetFrameSize(movieVideo, &rect.w, &rect.h);
    ret = sceMpegAvcCsc(movieVideo->mpeg, src, &rect, 0x200, buf);
    if (ret != 0) {
        ret = -1;
    } else {
        sceGuStart(0, g_MovieGeList, 0x10000);
        sceGuClear(GU_CLEAR_COLOR | GU_CLEAR_STENCIL | GU_CLEAR_DEPTH);
        sceGuEnable(GU_TEXTURE);
        sceGuSetStatus(GU_FRAGMENT_2X, 0);
        switch (movieVideo->pixelFormat) {
        case GU_FORMAT_565:
            sceGuTexMode(GU_FORMAT_565, 0, 0, 0);
            break;
        case GU_FORMAT_8888:
            sceGuTexMode(GU_FORMAT_8888, 0, 0, 0);
            break;
        case GU_FORMAT_5551:
            sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
            break;
        case GU_FORMAT_4444:
            sceGuTexMode(GU_FORMAT_4444, 0, 0, 0);
            break;
        }
        sceGuTexImage(0, 0x200, 0x200, 0x200, buf);
        sceGuBlendFunc(GU_ADD, GU_FIXED, GU_FIXED, -1, 0);
        sceGuEnable(GU_BLEND);
        sceGuColor(-1);
#ifdef CCC_PORT
        Label_Place(LABEL_MOVIE);
#endif
        int i = 0;
        do {
            sceGuSpriteMode(0x80, 0x110, (int)(scale * 128.0f), (int)h);
            sceGuDrawSprite((int)(originX + (i * 0x200 / 4) * scale), originY, 0, i * 0x200 / 4, 0, 0, 0);
            i++;
        } while (i < 4);
#ifdef CCC_PORT
        Label_Place(LABEL_MIDDLE);
#endif
        sceGuSetStatus(GU_FRAGMENT_2X, 1);
        sceGuFinish();
        sceGuSync(0, 0);
        if ((*(bool *)&g_MoviePlayback.skipping)) {
            sceGuStart(0, g_MovieGeList, 0x10000);
            sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
            sceGuEnable(GU_BLEND);
            sceGuDisable(GU_TEXTURE);
            sceGuColor(ClampFloatToInt(Clamp(g_MoviePlayback.fadeFrame / 5.0f, 0.0f, 1.0f) * 255.0f, 0, 255) << 24);
            sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_POS16), 2, 0, D_08A1D354);
            sceGuEnable(GU_TEXTURE);
            sceGuFinish();
            sceGuSync(0, 0);
            g_MoviePlayback.fadeFrame++;
        }
    }
    return ret;
}

int Movie_InitFrameBuffer(MovieVideo *movieVideo, void *mpeg, int count, int format, Addr sync)
{
    int ret = 0, i, size;
    char *base;
    movieVideo->frames = (void *)0;
    movieVideo->times = (void *)0;
    movieVideo->mpeg = (void *)mpeg;
    movieVideo->frameCount = count;
    movieVideo->sync = sync;
    movieVideo->sema = sceKernelCreateSema("lockSema", 0, 1, 1, 0);
    movieVideo->event = sceKernelCreateEventFlag("display_delay_flag", 0x200, 0, 0);
    movieVideo->frames = (void *)((REF(void) *)Heap_NewOrFail(
        Heap_Get(HEAP_GAME), movieVideo->frameCount * 4, 2, 0x10, HEAP_FILE, 0x9D));
    if (!((REF(void) *)movieVideo->frames)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieVideo->frameCount; i++)
        ((REF(void) *)movieVideo->frames)[i] = 0;
    ret = sceMpegAvcQueryYCbCrSize(((void *)movieVideo->mpeg), 1, 480, 272, &size);
    if (ret)
        goto fail;
    for (i = 0; i < movieVideo->frameCount; i++) {
        ((REF(void) *)movieVideo->frames)[i] = Heap_NewOrFail(Heap_Get(HEAP_GAME), size, 2, 0x40, HEAP_FILE, 0x9D);
        if (!((REF(void) *)movieVideo->frames)[i]) {
            ret = -1;
            goto fail;
        }
    }
    for (i = 0; i < movieVideo->frameCount; i++) {
        ret = sceMpegAvcInitYCbCr(((void *)movieVideo->mpeg), 1, 480, 272, ((REF(void) *)movieVideo->frames)[i]);
        if (ret)
            goto fail;
    }
    movieVideo->times =
        (void *)(Heap_NewOrFail(Heap_Get(HEAP_GAME), movieVideo->frameCount * 4, 2, 0x10, HEAP_FILE, 0x9D));
    if (!((void *)movieVideo->times)) {
        ret = -1;
        goto fail;
    }
    base = (char *)sceGeEdramGetAddr();
    movieVideo->pixelFormat = format;
    if (MovieVideo_ClearFrameSize(movieVideo)) {
        ret = -1;
        goto fail;
    }
    if (movieVideo->pixelFormat == GU_FORMAT_8888)
        base += VRAM_WORK_8888;
    else
        base += VRAM_WORK;
    movieVideo->frameBuffer = (void *)base;
    goto end;
fail:
    if (((REF(void) *)movieVideo->frames)) {
        for (i = 0; i < movieVideo->frameCount; i++) {
            if (((REF(void) *)movieVideo->frames)[i]) {
                Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieVideo->frames)[i]);
                ((REF(void) *)movieVideo->frames)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieVideo->frames));
        movieVideo->frames = (void *)0;
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((void *)movieVideo->times));
        movieVideo->times = (void *)0;
    }
end:
    return ret;
}

int Movie_RingFree(MovieRing *movieRing)
{
    return sceMpegRingbufferAvailableSize(movieRing->ring);
}

typedef struct Packet {
    char data[0x800];
} Packet;

int Movie_FillRing(int argc, REF(MovieRing) * argp)
{
    int size = 0;
    MovieRing *movieRing = *argp;
    int pos = 0;
    while (1) {
        MovieRing_UpdateState(movieRing);
        if (MovieRing_GetState(movieRing) == MOVIE_RING_DONE)
            break;
        size = sceMpegRingbufferAvailableSize(movieRing->ring);
        if (MovieRing_GetState(movieRing) == MOVIE_RING_READING) {
            size = sceMpegRingbufferPut(movieRing->ring, 0x20, size);
            if (size < 0) {
                MovieRing_SetState(movieRing, MOVIE_RING_FAILED);
                MovieRing_ReportBadRead(movieRing);
                size = 0;
            }
            pos += (Addr)((Packet *)0 + size);
            size = movieRing->streamSize;
        } else {
            size = movieRing->streamSize;
        }
        if (pos == size && MovieRing_GetState(movieRing) == MOVIE_RING_READING) {
            MovieRing_SetState(movieRing, MOVIE_RING_DONE);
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

void Movie_StartDemo(void *owner)
{
    if (!((O *)owner)->done) {
        char buf[0x80];
        int demoId = g_GameState.demoId;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, "movie/demo%02d.pmf", demoId);
        Movie_Play((Addr)buf);
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        ((O *)owner)->done = 1;
    }
}

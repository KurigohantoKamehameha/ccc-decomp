#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_funcs.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
struct Mode {
    int f0, pixelMode;
};

extern int g_MovieHasAudio, g_MovieInitFlags, g_MovieVideoThread, g_MovieReadThread, g_MovieAudioThread,
    g_MovieAudioFirst, D_08A2A160;
extern void *g_MovieStreams[2];
extern void *g_MovieVideo, *g_MovieRing, *g_MovieAudio, *g_MovieTime, *g_MovieSync, *g_MovieAccessUnits,
    *g_MovieAvcEsBuffer, *g_MovieRingBuffer, *g_MovieMpegWork, *g_MovieAtracEsBuffer;
extern int g_MovieFile;
extern int g_MovieMpeg, g_MovieMpegRing, D_08ADFCC0, D_08ADFD00, D_08ADFD40;
extern Mode D_08ADFD44;
extern const long long D_08A1D230;
extern const char D_08A1D240[1], D_08A1D274[1], D_08A1D278[1], D_08A1D280[1], D_08A1D298[1], D_08A1D29C[1],
    D_08A1D2AC[1], D_08A1D2B8[1];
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
long long func_0897EACC(int, long long, int);
int sceKernelStartThread(int, int, void *);
int sceKernelWaitThreadEnd(int, void *);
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
    MovieVideo_SetSize((MovieVideo *)auset, (int)g_MovieStreams[0], (int)&D_08ADFCC0, (int)g_MovieStreams[1], (int)&D_08ADFD00);
    state = g_MovieSync = Heap_NewOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1D240, 0x9D);
    if (!state)
        goto fail;
    MovieSync_Init((MovieSync *)state);
    frames = g_MovieVideo = Heap_NewOrFail(Heap_Get(3), 0x40, 2, 0x10, D_08A1D240, 0x9D);
    if (!frames)
        goto fail;
    if (Movie_InitFrameBuffer((MovieVideo *)frames, &g_MovieMpeg, 4, D_08ADFD44.pixelMode, (int)g_MovieSync) < 0)
        goto fail;
    if (g_MovieHasAudio == 1) {
        audio = g_MovieAudio = Heap_NewOrFail(Heap_Get(3), 0x28, 2, 0x10, D_08A1D240, 0x9D);
        if (!audio)
            goto fail;
        if (MovieAudio_Init((MovieAudio *)audio, outSize, 4, (int)g_MovieSync) < 0)
            goto fail;
    }
    file = g_MovieRing = Heap_NewOrFail(Heap_Get(3), 0x10, 2, 0x10, D_08A1D240, 0x9D);
    if (!file)
        goto fail;
    if (MovieRing_Setup((MovieRing *)file, (int)&g_MovieMpegRing, (int)g_MovieSync) < 0)
        goto fail;
    video = g_MovieTime = Heap_NewOrFail(Heap_Get(3), 0x20, 2, 0x10, D_08A1D240, 0x9D);
    if (!video)
        goto fail;
    if (MovieTime_Init((MovieTime *)video, (int)g_MovieVideo, (int)g_MovieAudio, 6) < 0)
        goto fail;
    g_MovieVideoThread = sceKernelCreateThread(D_08A1D29C, (void *)MovieVideo_ThreadMain, 0x3F, 0x1000, 0, 0);
    g_MovieReadThread = sceKernelCreateThread(D_08A1D2AC, (void *)Movie_FillRing, 0x41, 0x800, 0, 0);
    if (g_MovieHasAudio == 1)
        g_MovieAudioThread = sceKernelCreateThread(D_08A1D2B8, (void *)MovieAudio_ThreadMain, 0x3D, 0x800, 0, 0);
    if (func_0897EACC(g_MovieFile, start, 0) < D_08A1D230)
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

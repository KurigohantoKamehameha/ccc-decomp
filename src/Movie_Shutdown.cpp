#ifdef __cplusplus
extern "C" {
#endif
extern int g_MovieHasAudio;
extern int g_MovieInitFlags;
extern int g_MovieVideoThread;
extern int g_MovieReadThread;
extern int g_MovieAudioThread;
extern void *g_MovieStreams[2];
extern void *g_MovieVideo;
extern void *g_MovieRing;
extern void *g_MovieAudio;
extern void *g_MovieTime;
extern void *g_MovieSync;
extern void *g_MovieAccessUnits;
extern void *g_MovieAvcEsBuffer;
extern void *g_MovieRingBuffer;
extern void *g_MovieMpegWork;
extern void *g_MovieAtracEsBuffer;
extern int g_MovieFile;
extern int g_MovieMpeg;
extern int g_MovieMpegRing;
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
extern void MovieRing_Release(void *);
extern void MovieTime_Release(void *);
extern void MovieAudio_Release(void *);
extern void MovieVideo_Release(void *);
extern void MovieSync_Release(void *);
extern void *Heap_Get(int);
extern void Heap_FreeOrFail(void *, void *);
extern void sceMpegFreeAvcEsBuf(void *, void *);
extern void sceMpegUnRegistStream(void *, void *);
extern void func_0897EA4C(int);
extern void sceMpegDelete(void *);
extern void sceMpegRingbufferDestruct(void *);
extern void sceMpegFinish(void);
extern void Movie_UnloadModules(void);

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
        MovieAudio_Release(g_MovieAudio);
        Heap_FreeOrFail(Heap_Get(3), g_MovieAudio);
        g_MovieAudio = 0;
    }
    if (g_MovieVideo) {
        MovieVideo_Release(g_MovieVideo);
        Heap_FreeOrFail(Heap_Get(3), g_MovieVideo);
        g_MovieVideo = 0;
    }
    if (g_MovieSync) {
        MovieSync_Release(g_MovieSync);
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

#ifdef __cplusplus
}
#endif

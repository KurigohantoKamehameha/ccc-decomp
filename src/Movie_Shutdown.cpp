#ifdef __cplusplus
extern "C" {
#endif
extern int g_MovieHasAudio;
extern int D_08A2A11C;
extern int D_08A2A120;
extern int D_08A2A124;
extern int D_08A2A128;
extern void *D_08A2A12C[2];
extern void *D_08A2A134;
extern void *D_08A2A138;
extern void *D_08A2A13C;
extern void *D_08A2A140;
extern void *D_08A2A144;
extern void *D_08A2A148;
extern void *D_08A2A14C;
extern void *D_08A2A150;
extern void *D_08A2A154;
extern void *D_08A2A158;
extern int g_MovieFile;
extern int g_MovieMpeg;
extern int D_08ADFC40;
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
int Movie_Shutdown(void) {
    if (g_MovieHasAudio == 1) {
        sceKernelWaitThreadEnd(D_08A2A128, 0);
    }
    sceKernelWaitThreadEnd(D_08A2A120, 0);
    sceKernelWaitThreadEnd(D_08A2A124, 0);
    if (g_MovieHasAudio == 1) {
        sceKernelDeleteThread(D_08A2A128);
    }
    sceKernelDeleteThread(D_08A2A120);
    sceKernelDeleteThread(D_08A2A124);
    if (D_08A2A138) {
        MovieRing_Release(D_08A2A138);
        Heap_FreeOrFail(Heap_Get(3), D_08A2A138);
        D_08A2A138 = 0;
    }
    if (D_08A2A140) {
        MovieTime_Release(D_08A2A140);
        Heap_FreeOrFail(Heap_Get(3), D_08A2A140);
        D_08A2A140 = 0;
    }
    if (D_08A2A13C) {
        MovieAudio_Release(D_08A2A13C);
        Heap_FreeOrFail(Heap_Get(3), D_08A2A13C);
        D_08A2A13C = 0;
    }
    if (D_08A2A134) {
        MovieVideo_Release(D_08A2A134);
        Heap_FreeOrFail(Heap_Get(3), D_08A2A134);
        D_08A2A134 = 0;
    }
    if (D_08A2A144) {
        MovieSync_Release(D_08A2A144);
        Heap_FreeOrFail(Heap_Get(3), D_08A2A144);
        D_08A2A144 = 0;
    }
    if (D_08A2A148) {
        Heap_FreeOrFail(Heap_Get(3), D_08A2A148);
        D_08A2A148 = 0;
    }
    if (g_MovieHasAudio == 1) {
        if (D_08A2A158) {
            Heap_FreeOrFail(Heap_Get(3), D_08A2A158);
            D_08A2A158 = 0;
        }
    }
    if (D_08A2A14C) {
        sceMpegFreeAvcEsBuf(&g_MovieMpeg, D_08A2A14C);
    }
    if (D_08A2A12C[0]) {
        sceMpegUnRegistStream(&g_MovieMpeg, D_08A2A12C[0]);
    }
    if (g_MovieHasAudio == 1 && D_08A2A12C[1]) {
        sceMpegUnRegistStream(&g_MovieMpeg, D_08A2A12C[1]);
    }
    if (D_08A2A11C & 8) {
        func_0897EA4C(g_MovieFile);
    }
    if (D_08A2A11C & 4) {
        sceMpegDelete((&g_MovieMpeg));
    }
    if (D_08A2A11C & 2) {
        sceMpegRingbufferDestruct(&D_08ADFC40);
    }
    if (D_08A2A11C & 1) {
        sceMpegFinish();
    }
    if (D_08A2A154) {
        Heap_FreeOrFail(Heap_Get(3), D_08A2A154);
        D_08A2A154 = 0;
    }
    if (D_08A2A150) {
        Heap_FreeOrFail(Heap_Get(3), D_08A2A150);
        D_08A2A150 = 0;
    }
    Movie_UnloadModules();
    return 0;
}

#ifdef __cplusplus
}
#endif

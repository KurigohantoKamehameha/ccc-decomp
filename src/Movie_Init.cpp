extern "C" {
struct Mode { int f0, f4; };
extern int g_MovieHasAudio, D_08A2A11C, D_08A2A120, D_08A2A124, D_08A2A128, D_08A2A15C, D_08A2A160;
extern void *D_08A2A12C[2];
extern void *D_08A2A134, *D_08A2A138, *D_08A2A13C, *D_08A2A140, *D_08A2A144, *D_08A2A148, *D_08A2A14C, *D_08A2A150, *D_08A2A154, *D_08A2A158;
extern int g_MovieFile;
extern int g_MovieMpeg, D_08ADFC40, D_08ADFCC0, D_08ADFD00, D_08ADFD40;
extern Mode D_08ADFD44;
extern const long long D_08A1D230;
extern const char D_08A1D240[1], D_08A1D274[1], D_08A1D278[1], D_08A1D280[1], D_08A1D298[1], D_08A1D29C[1], D_08A1D2AC[1], D_08A1D2B8[1];
extern char _ctype_[];
int Movie_LoadModules(void); int sceMpegInit(void); int sceMpegRingbufferQueryMemSize(int); int sceMpegQueryMemSize(int);
void *Heap_Get(int); void *Heap_NewOrFail(void *, int, int, int, const char *, int);
int Movie_ReadSectors(void *, int, void *);
int sceMpegRingbufferConstruct(void *, int, void *, int, void *, void *); int sceMpegCreate(void *, void *, int, void *, int, int, int);
int sceMpegAvcDecodeMode(void *, void *); void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...);
int func_0897E9C8(int, const char *, const char *); int Movie_QueryStream(void *, void *, int *, int *);
void *sceMpegRegistStream(void *, int, int); void *sceMpegMallocAvcEsBuf(void *); int sceMpegInitAu(void *, void *, void *); int sceMpegQueryAtracEsSize(void *, int *, int *);
void MovieVideo_SetSize(void *, void *, void *, void *, void *); void MovieSync_Init(void *); int Movie_InitFrameBuffer(void *, void *, int, int, void *);
int MovieAudio_Init(void *, int, int, void *); int MovieRing_Setup(void *, void *, void *); int MovieTime_Init(void *, void *, void *, int);
int sceKernelCreateThread(const char *, void *, int, int, int, void *); int MovieVideo_ThreadMain(int, void *); int Movie_FillRing(int, void *); int MovieAudio_ThreadMain(int, void *);
long long func_0897EACC(int, long long, int); void MovieAudio_Reset(void *); void MovieVideo_Reset(void *); void MovieRing_SetFile(void *, int); void MovieTime_Reset(void *); void MovieSync_Clear(void *);
int sceKernelStartThread(int, int, void *); int Movie_FlushVideo(void *, void *, void *, void *, void *, void *, unsigned char); int sceKernelWaitThreadEnd(int, void *);
}
extern "C" int Movie_Init(const char *name)
{
    int first, esSize, outSize, start;
    char path[0x100];
    char upper[0x40];
    char *p;
    void *auset, *state, *frames, *audio, *file, *video;
    int ringSize, memSize, ret;
    if (Movie_LoadModules() < 0) goto fail;
    if (sceMpegInit()) goto fail;
    D_08A2A11C |= 1;
    ringSize = sceMpegRingbufferQueryMemSize(0x3C0);
    if (ringSize < 0) goto fail;
    memSize = sceMpegQueryMemSize(0);
    if (memSize < 0) goto fail;
    if (!(D_08A2A150 = Heap_NewOrFail(Heap_Get(3), ringSize, 2, 0x10, D_08A1D240, 0x9D))) goto fail;
    if (!(D_08A2A154 = Heap_NewOrFail(Heap_Get(3), memSize, 2, 0x10, D_08A1D240, 0x9D))) goto fail;
    if (sceMpegRingbufferConstruct(&D_08ADFC40, 0x3C0, D_08A2A150, ringSize, (void *)Movie_ReadSectors, &D_08ADFD40)) goto fail;
    D_08A2A11C |= 2;
    if (sceMpegCreate(&g_MovieMpeg, D_08A2A154, memSize, &D_08ADFC40, 0x200, 0, 0)) goto fail;
    D_08A2A11C |= 4;
    D_08ADFD44.f0 = -1;
    D_08ADFD44.f4 = 3;
    sceMpegAvcDecodeMode(&g_MovieMpeg, &D_08ADFD44);
    memset(path, 0, sizeof(path));
    memset(upper, 0, sizeof(upper));
    sprintf(upper, D_08A1D274, name);
    for (p = upper; *p; p++) *p = ((_ctype_ + 1)[*p] & 2 ? *p - 0x20 : *p);
    sprintf(path, D_08A1D278, D_08A1D280, upper);
    if (!(g_MovieFile = func_0897E9C8(0, path, D_08A1D298))) goto fail;
    D_08A2A11C |= 8;
    if (Movie_QueryStream(&g_MovieMpeg, &D_08ADFD40, &first, &start)) goto fail;
    if (!(D_08A2A12C[0] = sceMpegRegistStream(&g_MovieMpeg, 0, 0))) goto fail;
    if (g_MovieHasAudio == 1) {
        if (!(D_08A2A12C[1] = sceMpegRegistStream(&g_MovieMpeg, 1, 0))) goto fail;
    }
    D_08A2A14C = sceMpegMallocAvcEsBuf(&g_MovieMpeg);
    if (!D_08A2A14C) goto fail;
    if (sceMpegInitAu(&g_MovieMpeg, D_08A2A14C, &D_08ADFCC0)) goto fail;
    if (g_MovieHasAudio == 1) {
        if (sceMpegQueryAtracEsSize(&g_MovieMpeg, &esSize, &outSize)) goto fail;
        D_08A2A158 = Heap_NewOrFail(Heap_Get(3), esSize, 2, 0x40, D_08A1D240, 0x9D);
        if (!D_08A2A158) goto fail;
        if (sceMpegInitAu(&g_MovieMpeg, D_08A2A158, &D_08ADFD00)) goto fail;
    }
    auset = D_08A2A148 = Heap_NewOrFail(Heap_Get(3), 0x10, 2, 0x10, D_08A1D240, 0x9D);
    if (!auset) goto fail;
    MovieVideo_SetSize(auset, D_08A2A12C[0], &D_08ADFCC0, D_08A2A12C[1], &D_08ADFD00);
    state = D_08A2A144 = Heap_NewOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1D240, 0x9D);
    if (!state) goto fail;
    MovieSync_Init(state);
    frames = D_08A2A134 = Heap_NewOrFail(Heap_Get(3), 0x40, 2, 0x10, D_08A1D240, 0x9D);
    if (!frames) goto fail;
    if (Movie_InitFrameBuffer(frames, &g_MovieMpeg, 4, D_08ADFD44.f4, D_08A2A144) < 0) goto fail;
    if (g_MovieHasAudio == 1) {
        audio = D_08A2A13C = Heap_NewOrFail(Heap_Get(3), 0x28, 2, 0x10, D_08A1D240, 0x9D);
        if (!audio) goto fail;
        if (MovieAudio_Init(audio, outSize, 4, D_08A2A144) < 0) goto fail;
    }
    file = D_08A2A138 = Heap_NewOrFail(Heap_Get(3), 0x10, 2, 0x10, D_08A1D240, 0x9D);
    if (!file) goto fail;
    if (MovieRing_Setup(file, &D_08ADFC40, D_08A2A144) < 0) goto fail;
    video = D_08A2A140 = Heap_NewOrFail(Heap_Get(3), 0x20, 2, 0x10, D_08A1D240, 0x9D);
    if (!video) goto fail;
    if (MovieTime_Init(video, D_08A2A134, D_08A2A13C, 6) < 0) goto fail;
    D_08A2A120 = sceKernelCreateThread(D_08A1D29C, (void *)MovieVideo_ThreadMain, 0x3F, 0x1000, 0, 0);
    D_08A2A124 = sceKernelCreateThread(D_08A1D2AC, (void *)Movie_FillRing, 0x41, 0x800, 0, 0);
    if (g_MovieHasAudio == 1) D_08A2A128 = sceKernelCreateThread(D_08A1D2B8, (void *)MovieAudio_ThreadMain, 0x3D, 0x800, 0, 0);
    if (func_0897EACC(g_MovieFile, start, 0) < D_08A1D230) goto fail;
    if (g_MovieHasAudio == 1) MovieAudio_Reset(D_08A2A13C);
    MovieVideo_Reset(D_08A2A134);
    MovieRing_SetFile(D_08A2A138, first);
    MovieTime_Reset(D_08A2A140);
    MovieSync_Clear(D_08A2A144);
    if (g_MovieHasAudio == 1) sceKernelStartThread(D_08A2A128, 4, &D_08A2A140);
    sceKernelStartThread(D_08A2A120, 4, &D_08A2A140);
    sceKernelStartThread(D_08A2A124, 4, &D_08A2A138);
    D_08A2A15C = 1;
    D_08A2A160 = -1;
    ret = Movie_FlushVideo(&g_MovieMpeg, &D_08ADFC40, D_08A2A148, D_08A2A138, D_08A2A140, D_08A2A144, 0);
    if (ret == 0) {
        if (g_MovieHasAudio == 1) sceKernelWaitThreadEnd(D_08A2A128, 0);
        sceKernelWaitThreadEnd(D_08A2A120, 0);
        sceKernelWaitThreadEnd(D_08A2A124, 0);
    } else if (ret < 0) goto fail;
    return 0;
fail:
    return -1;
}

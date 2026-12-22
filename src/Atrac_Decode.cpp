#ifdef __cplusplus
extern "C" {
#endif
typedef struct Stream { int p0[3]; int ch; int f10; int id; int vol; } Stream;
extern unsigned char D_08ADFB70[2], D_08ADFB72[2], D_08ADFB84[2];
extern int D_08ADFB74[2], D_08ADFB7C[2], D_08ADFB88[2], D_08A29A78[2], D_08A29A80[2], D_08A29A88[2];
int Atrac_Open(Stream *, int);
void Atrac_Close(Stream *);
void Atrac_GetStreamInfo(Stream *);
int sceAtracGetRemainFrame(int, int *);
int sceAtracDecodeData(int, void *, int *, int *, int *);
int sceAtracGetInternalErrorInfo(int, int *);
int sceAtracGetNextDecodePosition(int, int *);
int sceKernelExitDeleteThread(int);
int sceKernelDelayThread(int);
void func_08999EF8(int, int);
void func_08999F68(int, int, int, void *);
void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);
static inline int Half(int n) { return n / 2; }
int Atrac_Decode(int size, Stream *s) {
    int ch = s->ch;
    int remain, half, wr, rd, vol, end, n, err;
    int *buf;
    float gain;
    int on;
    D_08ADFB74[ch] = s->vol;
    D_08ADFB84[ch] = 0;
    if (Atrac_Open(s, 0x80) < 0) {
        D_08A29A80[ch] = 0; D_08ADFB72[ch] = 0; D_08ADFB70[ch] = 0; D_08ADFB88[ch] = 0; D_08ADFB84[ch] = 0;
        sceKernelExitDeleteThread(0);
        return -1;
    }
    { int *pr = &remain; *pr = 0; sceAtracGetRemainFrame(s->id, pr); }
    half = Half(remain);
    if (half < 1) half = 1;
    buf = (int *)((D_08A29A78[ch] + 0x3C) & ~0x3F);
    wr = 0; rd = 0; vol = 0x8000;
    while (D_08A29A88[ch] > 0) sceKernelDelayThread(10000);
    D_08ADFB88[ch] = 3;
    on = 1;
    do {
        int avail;
        if (sceAtracDecodeData(s->id, buf + wr, &n, &end, &remain) < 0) sceAtracGetInternalErrorInfo(s->id, &err);
        gain = D_08ADFB74[ch] * 256.0f * (1.0f / 32768.0f);
        wr = (int)((unsigned int)wr + n); avail = wr - rd;
        if (avail >= 0x800) {
            int m = avail & ~0x3F, v;
            D_08ADFB84[ch] = 0;
            func_08999EF8(ch, m);
            v = (int)(vol * gain);
            func_08999F68(ch, v, v, buf + rd);
            rd += m;
        }
        D_08ADFB84[ch] = on;
        if (wr >= 0x1800) { wr -= rd; memcpy(buf, buf + rd, wr * 4); rd = 0; }
        if (half >= remain && remain != -1 && remain != -2) Atrac_GetStreamInfo(s);
        if (D_08ADFB72[ch]) { vol = 0; end = on; }
        sceKernelDelayThread(10000);
    } while (!end);
    sceAtracGetNextDecodePosition(s->id, &D_08ADFB7C[ch]);
    if (vol && rd < wr) {
        int v, left = wr - rd; left = 0x800 - left; memset(buf + wr, 0, left * 4);
        func_08999EF8(s->ch, 0x800);
        v = (int)(vol * gain);
        func_08999F68(ch, v, v, buf + rd);
    }
    func_08999F68(ch, vol, vol, 0);
    Atrac_Close(s);
    D_08A29A80[ch] = 0;
    sceKernelExitDeleteThread(0);
    return 0;
}
#ifdef __cplusplus
}
#endif

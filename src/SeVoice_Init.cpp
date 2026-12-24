struct EffectParam {
    int mask;
    int type;
    int delay;
    int feedback;
    int volLeft;
    int volRight;
    int dry;
    int wet;
};

extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Mem_New(unsigned);
int func_0899A054(int, int);
int func_08999EF8(int, int);
int func_0899B548(int);
int sceSsSetEffectParam(struct EffectParam *);
void SeVoice_Clear(void);
int Sound_StartThread(void);
extern const char D_089BE878[1];
extern void *g_SeVoiceBuffers[2];
extern void *g_SeVoices;
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE878, 0x9D);
}

extern "C" int SeVoice_Init(void)
{
    int i, r;
    struct EffectParam p;
    for (i = 0; i < 2; i++)
        g_SeVoiceBuffers[i] = New(0x400, 0x40);
    r = func_0899A054(2, 0);
    if (r < 0)
        return r;
    r = func_08999EF8(2, 0x100);
    if (r < 0)
        return r;
    r = func_0899B548(0x20);
    if (r < 0)
        return r;
    p.mask = -1;
    p.type = 3;
    p.delay = 0;
    p.feedback = 0;
    p.volLeft = 0x1000;
    p.volRight = 0x1000;
    p.dry = 1;
    p.wet = 1;
    r = sceSsSetEffectParam(&p);
    if (r < 0)
        return r;
    g_SeVoices = Mem_New(0x588);
    SeVoice_Clear();
    r = Sound_StartThread();
    if (r < 0)
        return r;
    return 0;
}

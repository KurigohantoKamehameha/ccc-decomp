#ifdef __cplusplus
extern "C" {
#endif
typedef struct Snap {
    int work;

    union {
        signed char flags;

        struct {
            signed char busy : 1, ready : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 3;
        };
    };

    char p5[3];
    void *data;
    char pC[2];
    signed char frame, kind, totalFrames;
} Snap;

typedef struct Vtx {
    short u, v, x, y, z;
} Vtx;

extern Snap g_ScreenBreak;
extern void *g_EffectWorkBuffer;
extern int g_FrameIndex;
void ScreenFx_Stop(void);
void Random_Seed(int);
void ScreenBreak_InitQuads(void);
void ScreenBreak_InitShards(void);
void *EffectScreen_GetDrawBuffer(void);
char *sceGeEdramGetAddr(void);
int sceGuGetAllStatus(void);
void sceGuDrawBufferList(int, int, int);
void sceGuDisable(int);
void sceGuTexFilter(int, int);
void sceGuTexFunc(int, int);
void sceGuScissor(int, int, int, int);
void sceGuTexMode(int, int, int, int);
void sceGuClear(int);
void sceGuSetStatus(int, int);
void sceGuTexImage(int, int, int, int, void *);
void *sceGuGetMemory(int);
void sceGuEnable(int);
void sceGuColor(int);
void sceGuDrawArrayN(int, int, int, int, const void *, const void *);
void sceGuCopyImage(int, int, int, int, int, int, void *, int, int, int, void *);
void sceGuTexSync(void);
void sceGuTexFlush(void);
void sceGuSetAllStatus(int);

static inline void Put(Vtx *p, int u, int v, int x, int y, int z)
{
    p->u = u;
    p->v = v;
    p->x = x;
    p->y = y;
    p->z = z;
}

static inline void Step(int kind)
{
    switch (kind) {
    case 0:
        ScreenBreak_InitQuads();
        break;
    case 1:
        ScreenBreak_InitShards();
        break;
    }
}

void ScreenBreak_Start(int kind)
{
    Snap *s = &g_ScreenBreak;
    if ((s->flags & 1) || !g_EffectWorkBuffer)
        return;
    ScreenFx_Stop();
    Random_Seed(0);
    if (!g_ScreenBreak.work)
        return;
    Step(kind);
    s->kind = kind;
    {
        void *tex = EffectScreen_GetDrawBuffer();
        char *vram = sceGeEdramGetAddr();
        int st = sceGuGetAllStatus();
        Vtx *v;
        sceGuDrawBufferList(1, 0xCC000, 0x100);
        sceGuDisable(5);
        sceGuTexFilter(1, 1);
        sceGuTexFunc(0, 0);
        sceGuScissor(0, 0, 0x100, 0x80);
        sceGuDisable(6);
        sceGuTexMode(1, 0, 0, 0);
        sceGuDisable(4);
        sceGuDisable(1);
        sceGuClear(1);
        sceGuSetStatus(0x15, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, tex);
        v = (Vtx *)sceGuGetMemory(0xA0);
        Put(&v[0], 0, 0, 0, 0, 0);
        Put(&v[1], 60, 272, 32, 128, 0);
        Put(&v[2], 60, 0, 32, 0, 0);
        Put(&v[3], 120, 272, 64, 128, 0);
        Put(&v[4], 120, 0, 64, 0, 0);
        Put(&v[5], 180, 272, 96, 128, 0);
        Put(&v[6], 180, 0, 96, 0, 0);
        Put(&v[7], 240, 272, 128, 128, 0);
        Put(&v[8], 240, 0, 128, 0, 0);
        Put(&v[9], 300, 272, 160, 128, 0);
        Put(&v[10], 300, 0, 160, 0, 0);
        Put(&v[11], 360, 272, 196, 128, 0);
        Put(&v[12], 360, 0, 192, 0, 0);
        Put(&v[13], 420, 272, 224, 128, 0);
        Put(&v[14], 420, 0, 224, 0, 0);
        Put(&v[15], 480, 272, 256, 128, 0);
        sceGuEnable(9);
        sceGuColor(-1);
        sceGuDrawArrayN(6, 0x800102, 2, 8, 0, v);
        sceGuDrawBufferList(1, g_FrameIndex & 1 ? 0x44000 : 0, 0x200);
        sceGuScissor(0, 0, 480, 272);
        s->data = g_EffectWorkBuffer;
        sceGuCopyImage(1, 0, 0, 0x100, 0x80, 0x100, (void *)((unsigned int)vram + 0xCC000u), 0, 0, 0x100, s->data);
        sceGuTexSync();
        sceGuTexFlush();
        sceGuSetAllStatus(st);
        s->busy = 1;
        s->b4 = 0;
        s->ready = 1;
        s->frame = 0;
        s->totalFrames = 0;
    }
}
#ifdef __cplusplus
}
#endif

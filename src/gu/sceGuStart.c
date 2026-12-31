#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx
{
    REF(unsigned) f0;
    REF(unsigned) start;
    REF(unsigned) current;
    int size;
    int finished;
    char pad[0x88];
    int psm;
    int fA0;
    int fA4;
    char pad2[0x50];
    int parent;
} GuCtx;
typedef struct GuState
{
    int inited;
    int started;
    int f8;
    int index;
    int callMode;
    unsigned edram;
    int list0;
    int list1;
    int cb;
    int psm;
    int width;
    unsigned drawbuf;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    unsigned states;
    REF(GuCtx) ctx;
    GuCtx contexts[5];
} GuState;
extern GuState D_08AF2C84;
extern int D_08AF2C7C;
extern const int D_08A271A0[16];
extern int D_08A27190[4];
int sceKernelCpuSuspendIntr(void);
void sceKernelCpuResumeIntr(int);
int sceGeListEnQueue(const void *, void *, int, void *);
void sceGuSetDither(const int *);
void sceGuPatchDivide(int, int);
void sceGuColorMaterial(int);
void sceGuSpecular(float);
void sceGuTexScale(float, float);
inline static void cmd(int c, int a)
{
    *D_08AF2C84.ctx->current++ = (c << 24) | a;
}

#ifdef CCC_PORT
static inline UAddr Uncached(const void *p) { return (UAddr)p; }
#else
static inline unsigned Uncached(const void *p) { return __builtin_allegrex_ins(0x40000000, (int)p, 0, 29); }
#endif
static inline int IsUncached(const void *p) { return ((UAddr)p & 0x40000000) != 0; }
int sceGuStart(int mode, void *list, int size)
{
    int r;
    int intr;
    UAddr addr;
    if (D_08AF2C84.inited == 0)
    {
        D_08AF2C84.ctx = 0;
        return 0x80000001;
    }
    intr = sceKernelCpuSuspendIntr();
    if (D_08AF2C84.contexts[mode].parent >= 0)
    {
        sceKernelCpuResumeIntr(intr);
        D_08AF2C84.ctx = 0;
        return 0x80000021;
    }
    D_08AF2C84.contexts[mode].parent = D_08AF2C84.index;
    D_08AF2C84.ctx = &D_08AF2C84.contexts[mode];
    D_08AF2C84.index = mode;
    sceKernelCpuResumeIntr(intr);
    if ((mode == 3) || (mode == 4))
    {
        addr = __builtin_allegrex_ext((Addr) list, 0, 29);
        D_08AF2C84.ctx->current = D_08AF2C84.ctx->start = (unsigned *) addr;
        D_08AF2C84.ctx->size = size;
    }
    else
    {
        addr = Uncached(list);
        D_08AF2C84.ctx->current = D_08AF2C84.ctx->start = (unsigned *) addr;
        D_08AF2C84.ctx->size = size;
        if (!IsUncached(list))
        {
            intr = sceKernelCpuSuspendIntr();
            __builtin_allegrex_cache(0x1B, list);
            for (;;)
            {
                if (((Addr) D_08AF2C84.ctx->current & 0x3F) == 0)
                    break;
                *D_08AF2C84.ctx->current++ = 0;
            }
            sceKernelCpuResumeIntr(intr);
        }
    }
    if (D_08AF2C84.index == 0)
    {
        D_08AF2C7C = 0;
        r = sceGeListEnQueue(D_08AF2C84.ctx->start, D_08AF2C84.ctx->current, D_08AF2C84.cb, D_08A27190);
        if (r < 0)
        {
            return r;
        }
        D_08AF2C84.list0 = r;
    }
    if (D_08AF2C84.started == 0)
    {
        sceGuSetDither(D_08A271A0);
        sceGuPatchDivide(16, 16);
        sceGuColorMaterial(7);
        sceGuSpecular(1.0f);
        sceGuTexScale(1.0f, 1.0f);
        D_08AF2C84.started = 1;
    }
    if ((D_08AF2C84.index == 0) && (D_08AF2C84.width != 0))
    {
        int psm = D_08AF2C84.psm;
        int a = D_08AF2C84.f3C;
        int b = D_08AF2C84.f40;
        D_08AF2C84.ctx->psm = psm;
        D_08AF2C84.ctx->fA0 = a;
        D_08AF2C84.ctx->fA4 = b;
        {
            unsigned d = D_08AF2C84.drawbuf;
            int p = D_08AF2C84.psm;
            int w = D_08AF2C84.width;
            int stride = 0x9D000000;
            cmd(0xD2, p);
            *D_08AF2C84.ctx->current++ = ((__builtin_allegrex_ext(d, 24, 4) << 16) | stride) | w;
            cmd(0x9C, d & 0xFFFFFF);
        }
    }
    return 0;
}

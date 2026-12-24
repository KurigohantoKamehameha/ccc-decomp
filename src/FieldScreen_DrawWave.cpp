#include "game/gfx_vertex.h"
#include "game/field_wave.h"
#ifdef __cplusplus
extern "C" {
#endif

extern int g_FrameIndex;
extern int g_Camera;
FieldWave *BgField_GetWave(void);
void sceGuDrawBufferList(int, int, int);
void sceGuDisable(int);
void sceGuTexFilter(int, int);
void sceGuTexFunc(int, int);
void sceGuScissor(int, int, int, int);
void sceGuEnable(int);
void sceGuTexMode(int, int, int, int);
void sceGuClear(int);
void sceGuSetStatus(int, int);
char *sceGeEdramGetAddr(void);
void sceGuTexImage(int, int, int, int, void *);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
void sceGuDepthBuffer(int, int);
void sceGuClearColor(int);
void sceGuOffset(int, int);
void Gfx_ResetState(void);
int sceGuGetAllStatus(void);
void GameCamera_ApplyViewport(int, int);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuDepthMask(int);
void sceGuSetAllStatus(int);
float Vfpu_Sinf(float);

static inline void Pos(TexColorVertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Uv(TexColorVertex *v, float s, float t)
{
    v->u = s;
    v->v = t;
}

static inline void Rect(TexColorVertex *v, float x0, float y0, float x1, float y1)
{
    Pos(&v[0], x0, y0, 0.0f);
    Pos(&v[1], x1, y0, 0.0f);
    Pos(&v[2], x0, y1, 0.0f);
    Pos(&v[3], x1, y1, 0.0f);
}

static inline int Index(void)
{
    int i = 0;
    if (g_FrameIndex & 1)
        i = 1;
    return i;
}

static inline int Off(int i)
{
    int o = 0;
    if (i)
        o = 0x44000;
    return o;
}

static inline int Back(void)
{
    return Off(Index());
}

void FieldScreen_DrawWave(int arg0, int arg1, int arg2, int arg3)
{
    FieldWave *w = BgField_GetWave();
    int st, phase, scroll;
    float cur, prev, a_step, y, base;
    if (!w->on)
        return;
    sceGuDrawBufferList(1, 0xCC000, 0x100);
    sceGuDisable(5);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuScissor(0, 0, 0x100, 0x100);
    sceGuEnable(9);
    sceGuDisable(6);
    sceGuTexMode(1, 0, 0, 0);
    sceGuDisable(4);
    sceGuDisable(1);
    sceGuClear(1);
    sceGuSetStatus(0x15, 0);
    char *vram = sceGeEdramGetAddr();
    int back = Back();
    sceGuTexImage(0, 0x200, 0x200, 0x200, back + vram);
    {
        TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
        Rect(v, 0.0f, 0.0f, 256.0f, 256.0f);
        for (int i = 0; i < 4; i++)
            v[i].color = -1;
        Uv(&v[0], 0.0f, 0.0f);
        Uv(&v[1], 480.0f, 0.0f);
        Uv(&v[2], 0.0f, 272.0f);
        Uv(&v[3], 480.0f, 272.0f);
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
    }
    scroll = Back();
    sceGuDrawBufferList(1, scroll, 0x200);
    sceGuScissor(0, 0, 480, 272);
    sceGuDepthBuffer(0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    st = sceGuGetAllStatus();
    GameCamera_ApplyViewport(g_Camera, 0);
    sceGuDisable(5);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexImage(0, 0x100, 0x100, 0x100, (void *)((unsigned int)sceGeEdramGetAddr() + 0xCC000u));
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuEnable(9);
    sceGuEnable(4);
    sceGuDisable(1);
    sceGuDisable(5);
    sceGuSetStatus(0x15, 1);
    sceGuEnable(6);
    sceGuDepthMask(1);
    phase = w->phase;
    scroll = 0;
    TexColorVertex *mem = (TexColorVertex *)sceGuGetMemory(0x1B00);
    a_step = w->amplitude / w->steps;
    y = 0.0f;
    prev = cur = a_step;
    base = phase;
    for (int row = 0; row < 9; row++) {
        TexColorVertex *v = mem + row * 32;
        float x = 0.0f;
        int i = 0;
        float a = (phase + scroll) * 0.017453292f;
        float t = 30.117647f;
        t *= row;
        for (TexColorVertex *q = v; i < 32; i += 2, q += 2) {
            Pos(&q[0], x, y, 0.0f);
            Pos(&q[1], x, q[0].y + 32.0f, 0.0f);
            {
                int c = w->color;
                q[0].color = c;
                q[1].color = c;
            }
            float u = (i >> 1) * 17.066668f;
            q[0].u = u + Vfpu_Sinf((phase + scroll) * 0.017453292f) * prev;
            if (q[0].u < 0.0f)
                q[0].u = 0.0f;
            if (!(q[0].u <= 256.0f))
                q[0].u = 256.0f;
            q[0].v = t;
            q[1].u = u + Vfpu_Sinf((base + row * w->speed) * 0.017453292f) * cur;
            if (q[1].u < 0.0f)
                q[1].u = 0.0f;
            if (!(q[1].u <= 256.0f))
                q[1].u = 256.0f;
            q[1].v = q[0].v + 30.117647f;
            x += 32.0f;
        }
        prev = cur;
        cur = a_step + cur;
        if (w->amplitude < cur)
            cur = w->amplitude;
        cur *= w->fade;
        sceGuDrawArray(4, 0x80019F, 32, 0, v);
        y += 32.0f;
        scroll = (int)(row * w->speed);
    }
    if (w->flash) {
        sceGuDisable(9);
        sceGuBlendFunc(1, 2, 0, 0, 0);
        TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
        Rect(v, 0.0f, 0.0f, 480.0f, 272.0f);
        for (int i = 0; i < 4; i++) {
            v[i].u = 0.0f;
            v[i].v = 0.0f;
            v[i].color = -1;
        }
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
        sceGuEnable(9);
    }
    sceGuDepthMask(0);
    sceGuSetAllStatus(st);
    sceGuEnable(1);
}
#ifdef __cplusplus
}
#endif

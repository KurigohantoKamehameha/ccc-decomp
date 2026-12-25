#include "game/bg_field_funcs.h"
#include "game/camera_globals.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/field_screen_funcs.h"
#include "game/field_screen_globals.h"
#include "game/field_wave.h"
#include "game/frame_globals.h"
#include "game/game_camera_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mob_layout.h"
#include "game/psp_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_state.h"
#include "game/vfpu_funcs.h"

extern "C" {
char *sceGeEdramGetAddr(void);
}

void FieldScreen_ResetState(void)
{
    memset((&g_SavedScreenFilter), 0, 0x38);
    memset((&g_SavedFieldState), 0, 0x48);
    ScreenFilter_Clear();
}

void *FieldScreen_GetBarModePtr(void)
{
    return g_ScreenBars;
}

void *FieldScreen_GetScriptVar14Ptr(void)
{
    return (((char *)g_ScreenBars)) + 4;
}

void *FieldScreen_GetScriptVar15Ptr(void)
{
    return (((char *)g_ScreenBars)) + 8;
}

void FieldScreen_StartFade(int a, int b, int c, int d)
{
    struct FieldScene *f = (FieldScene *)Field_Get();
    struct MobLayout *s;
    struct RenderTask *r;
    if (!f)
        return;
    s = ((MobLayout *)&f->script);
    r = (struct RenderTask *)(((char *)((Script *)s->parentScript)->tasks) + 0x8AC0);
    RenderTask_Clear(r);
    r->type = 2;
    r->param = (void *)0x1E0;
    r->param2 = 0x110;
    r->position[0].current = 240.0f;
    r->position[0].base = 240.0f;
    r->position[1].current = 136.0f;
    r->position[1].base = 136.0f;
    r->position[0].flags |= 0x80000000;
    r->position[1].flags |= 0x80000000;
    r->color.from = a;
    r->color.to = b;
    r->color.duration = c;
    r->color.time = 0;
    r->color.current = r->color.from;
    r->priority = 0xF;
    s->layer = d;
    r->color.flags |= 1;
    r->flags |= 3;
    RenderTask_BuildMatrix(s, 0x4A, r, 0);
}

int FieldScreen_IsFadeDone(void)
{
    int temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    temp_v0 = Field_GetScript();
    if (temp_v0 != 0) {
        temp_a0_2 = (*(void **)((char *)((*(void **)((char *)temp_v0 + 0xD4))) + 0x88));
        if ((*(int *)((char *)temp_a0_2 + 0x8C50)) & 1) {
            temp_a0 = ((void *)((signed char *)temp_a0_2 + 0x8AC0));
            return (*(int *)((char *)temp_a0 + 0x194)) == ((*(int *)((char *)temp_a0 + 0x198)) << 8);
        }
    }
    return 1;
}

struct Q {
    char p[0x88];
    struct RenderTask *tasks;
};

struct T {
    char p[0x50];
    struct MobLayout s;
};

void FieldScreen_StartFieldFade(int a, int b, int c)
{
    struct FieldScene *f = (FieldScene *)Field_Get();
    struct MobLayout *s;
    struct RenderTask *r;
    if (!f)
        return;
    if (!((struct T *)f->screenTask))
        return;
    s = &((struct T *)f->screenTask)->s;
    r = ((struct Q *)s->parentScript)->tasks;
    RenderTask_Clear(r);
    r->type = 2;
    r->param = (void *)0x1E0;
    r->param2 = 0x110;
    r->position[0].current = 240.0f;
    r->position[0].base = 240.0f;
    r->position[1].current = 136.0f;
    r->position[1].base = 136.0f;
    r->position[0].flags |= 0x80000000;
    r->position[1].flags |= 0x80000000;
    r->color.from = a;
    r->color.to = b;
    r->color.duration = c;
    r->color.time = 0;
    r->color.current = r->color.from;
    r->priority = 0xF;
    r->color.flags |= 1;
    r->flags |= 3;
    RenderTask_BuildMatrix(s, 0, r, 0);
}

typedef struct X {
    char pad[0x190];
    int fadeFlags;
    int fadeTime;
    int fadeDuration;
} X;

typedef struct Y {
    char pad[0x88];
    X *tasks;
} Y;

typedef struct Sub {
    char pad[0xD4];
    Y *owner;
} Sub;

typedef struct P {
    char pad[0x50];
    Sub sub;
} P;

int FieldScreen_IsFieldFadeDone(void)
{
    FieldScene *f = (FieldScene *)Field_Get();
    P *p;
    Sub *s;
    if (f == 0)
        return 1;
    p = (P *)f->screenTask;
    if (p == 0)
        return 1;
    s = &p->sub;
    if (s) {
        X *x = s->owner->tasks;
        if (x->fadeFlags & 1)
            return x->fadeTime == x->fadeDuration << 8;
    }
    return 1;
}

void FieldScreen_SetFilterOn(unsigned char a)
{
    int *p = (int *)ScreenFilter_Get();
    *p = a ? (*(int *)&g_SavedScreenFilter) : 0;
}

static inline void SetPos(TexColorVertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void SetUv(TexColorVertex *v, float s, float t)
{
    v->u = s;
    v->v = t;
}

static inline void Rect(TexColorVertex *v, float x0, float y0, float x1, float y1)
{
    SetPos(&v[0], x0, y0, 0.0f);
    SetPos(&v[1], x1, y0, 0.0f);
    SetPos(&v[2], x0, y1, 0.0f);
    SetPos(&v[3], x1, y1, 0.0f);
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

void FieldScreen_DrawWave(void)
{
    FieldWave *w = (FieldWave *)BgField_GetWave();
    int st, phase, scroll;
    float cur, prev, a_step, y, base;
    if (!w->on)
        return;
    sceGuDrawBufferList((void *)1, (int *)0xCC000, 0x100);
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
        SetUv(&v[0], 0.0f, 0.0f);
        SetUv(&v[1], 480.0f, 0.0f);
        SetUv(&v[2], 0.0f, 272.0f);
        SetUv(&v[3], 480.0f, 272.0f);
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, v);
    }
    scroll = Back();
    sceGuDrawBufferList((void *)1, (int *)scroll, 0x200);
    sceGuScissor(0, 0, 480, 272);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    st = (int)sceGuGetAllStatus();
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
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
            SetPos(&q[0], x, y, 0.0f);
            SetPos(&q[1], x, q[0].y + 32.0f, 0.0f);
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
        sceGuDrawArray(4, (void *)0x80019F, 32, 0, v);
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
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, v);
        sceGuEnable(9);
    }
    sceGuDepthMask(0);
    sceGuSetAllStatus((void *)st);
    sceGuEnable(1);
}

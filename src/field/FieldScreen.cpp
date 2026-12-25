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
    memset(&g_SavedScreenFilter, 0, 0x38);
    memset(&g_SavedFieldState, 0, 0x48);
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

void FieldScreen_StartFade(int fromColor, int toColor, int duration, int layer)
{
    struct FieldScene *scene = (FieldScene *)Field_Get();
    struct MobLayout *layout;
    struct RenderTask *task;
    if (!scene)
        return;
    layout = ((MobLayout *)&scene->script);
    task = (struct RenderTask *)(((char *)((Script *)layout->parentScript)->tasks) + 0x8AC0);
    RenderTask_Clear(task);
    task->type = 2;
    task->param = (void *)0x1E0;
    task->param2 = 0x110;
    task->position[0].current = 240.0f;
    task->position[0].base = 240.0f;
    task->position[1].current = 136.0f;
    task->position[1].base = 136.0f;
    task->position[0].flags |= 0x80000000;
    task->position[1].flags |= 0x80000000;
    task->color.from.word = fromColor;
    task->color.to.word = toColor;
    task->color.duration = duration;
    task->color.time = 0;
    task->color.current.word = task->color.from.word;
    task->priority = 0xF;
    layout->layer = layer;
    task->color.flags |= 1;
    task->flags |= 3;
    RenderTask_BuildMatrix(layout, 0x4A, task, 0);
}

int FieldScreen_IsFadeDone(void)
{
    int script;
    void *task;
    void *tasks;

    script = Field_GetScript();
    if (script != 0) {
        tasks = (*(void **)((char *)((*(void **)((char *)script + 0xD4))) + 0x88));
        if ((*(int *)((char *)tasks + 0x8C50)) & 1) {
            task = ((void *)((signed char *)tasks + 0x8AC0));
            return (*(int *)((char *)task + 0x194)) == ((*(int *)((char *)task + 0x198)) << 8);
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

void FieldScreen_StartFieldFade(int fromColor, int toColor, int duration)
{
    struct FieldScene *scene = (FieldScene *)Field_Get();
    struct MobLayout *layout;
    struct RenderTask *task;
    if (!scene)
        return;
    if (!((struct T *)scene->screenTask))
        return;
    layout = &((struct T *)scene->screenTask)->s;
    task = ((struct Q *)layout->parentScript)->tasks;
    RenderTask_Clear(task);
    task->type = 2;
    task->param = (void *)0x1E0;
    task->param2 = 0x110;
    task->position[0].current = 240.0f;
    task->position[0].base = 240.0f;
    task->position[1].current = 136.0f;
    task->position[1].base = 136.0f;
    task->position[0].flags |= 0x80000000;
    task->position[1].flags |= 0x80000000;
    task->color.from.word = fromColor;
    task->color.to.word = toColor;
    task->color.duration = duration;
    task->color.time = 0;
    task->color.current.word = task->color.from.word;
    task->priority = 0xF;
    task->color.flags |= 1;
    task->flags |= 3;
    RenderTask_BuildMatrix(layout, 0, task, 0);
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
    FieldScene *scene = (FieldScene *)Field_Get();
    P *screenTask;
    Sub *sub;
    if (scene == 0)
        return 1;
    screenTask = (P *)scene->screenTask;
    if (screenTask == 0)
        return 1;
    sub = &screenTask->sub;
    if (sub) {
        X *task = sub->owner->tasks;
        if (task->fadeFlags & 1)
            return task->fadeTime == task->fadeDuration << 8;
    }
    return 1;
}

void FieldScreen_SetFilterOn(unsigned char enabled)
{
    int *filter = (int *)ScreenFilter_Get();
    *filter = enabled ? (*(int *)&g_SavedScreenFilter) : 0;
}

static inline void SetPos(TexColorVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static inline void SetUv(TexColorVertex *vertex, float s, float t)
{
    vertex->u = s;
    vertex->v = t;
}

static inline void Rect(TexColorVertex *vertex, float x0, float y0, float x1, float y1)
{
    SetPos(&vertex[0], x0, y0, 0.0f);
    SetPos(&vertex[1], x1, y0, 0.0f);
    SetPos(&vertex[2], x0, y1, 0.0f);
    SetPos(&vertex[3], x1, y1, 0.0f);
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
    int offset = 0;
    if (i)
        offset = 0x44000;
    return offset;
}

static inline int Back(void)
{
    return Off(Index());
}

void FieldScreen_DrawWave(void)
{
    FieldWave *fieldWave = (FieldWave *)BgField_GetWave();
    int status, phase, scroll;
    float cur, prev, ampStep, y, base;
    if (!fieldWave->on)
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
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Rect(vertex, 0.0f, 0.0f, 256.0f, 256.0f);
        for (int i = 0; i < 4; i++)
            vertex[i].color = -1;
        SetUv(&vertex[0], 0.0f, 0.0f);
        SetUv(&vertex[1], 480.0f, 0.0f);
        SetUv(&vertex[2], 0.0f, 272.0f);
        SetUv(&vertex[3], 480.0f, 272.0f);
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
    }
    scroll = Back();
    sceGuDrawBufferList((void *)1, (int *)scroll, 0x200);
    sceGuScissor(0, 0, 480, 272);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    status = (int)sceGuGetAllStatus();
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
    phase = fieldWave->phase;
    scroll = 0;
    TexColorVertex *mem = (TexColorVertex *)sceGuGetMemory(0x1B00);
    ampStep = fieldWave->amplitude / fieldWave->steps;
    y = 0.0f;
    prev = cur = ampStep;
    base = phase;
    for (int row = 0; row < 9; row++) {
        TexColorVertex *vertex = mem + row * 32;
        float x = 0.0f;
        int i = 0;
        float angle = (phase + scroll) * 0.017453292f;
        float t = 30.117647f;
        t *= row;
        for (TexColorVertex *q = vertex; i < 32; i += 2, q += 2) {
            SetPos(&q[0], x, y, 0.0f);
            SetPos(&q[1], x, q[0].y + 32.0f, 0.0f);
            {
                int color = fieldWave->color;
                q[0].color = color;
                q[1].color = color;
            }
            float u = (i >> 1) * 17.066668f;
            q[0].u = u + Vfpu_Sinf((phase + scroll) * 0.017453292f) * prev;
            if (q[0].u < 0.0f)
                q[0].u = 0.0f;
            if (!(q[0].u <= 256.0f))
                q[0].u = 256.0f;
            q[0].v = t;
            q[1].u = u + Vfpu_Sinf((base + row * fieldWave->speed) * 0.017453292f) * cur;
            if (q[1].u < 0.0f)
                q[1].u = 0.0f;
            if (!(q[1].u <= 256.0f))
                q[1].u = 256.0f;
            q[1].v = q[0].v + 30.117647f;
            x += 32.0f;
        }
        prev = cur;
        cur = ampStep + cur;
        if (fieldWave->amplitude < cur)
            cur = fieldWave->amplitude;
        cur *= fieldWave->fade;
        sceGuDrawArray(4, (void *)0x80019F, 32, 0, vertex);
        y += 32.0f;
        scroll = (int)(row * fieldWave->speed);
    }
    if (fieldWave->flash) {
        sceGuDisable(9);
        sceGuBlendFunc(1, 2, 0, 0, 0);
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Rect(vertex, 0.0f, 0.0f, 480.0f, 272.0f);
        for (int i = 0; i < 4; i++) {
            vertex[i].u = 0.0f;
            vertex[i].v = 0.0f;
            vertex[i].color = -1;
        }
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
        sceGuEnable(9);
    }
    sceGuDepthMask(0);
    sceGuSetAllStatus((void *)status);
    sceGuEnable(1);
}

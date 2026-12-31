#include "game/addr.h"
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
#include "game/save.h"
#include "game/screen_filter.h"
#include "game/screen_filter_funcs.h"
#include "game/script_state.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/gu.h"
#include "game/vram.h"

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
    task->type = RENDER_TASK_IMAGE;
    task->param = (void *)0x1E0;
    task->param2 = 0x110;
    task->position[0].current = 240.0f;
    task->position[0].base = 240.0f;
    task->position[1].current = 136.0f;
    task->position[1].base = 136.0f;
    task->position[0].flags |= TASK_TRACK_USED;
    task->position[1].flags |= TASK_TRACK_USED;
    task->color.from.word = fromColor;
    task->color.to.word = toColor;
    task->color.duration = duration;
    task->color.time = 0;
    task->color.current.word = task->color.from.word;
    task->priority = 0xF;
    layout->layer = layer;
    task->color.flags |= 1 << TASK_COLOR_FADE;
    task->flags |= RENDER_TASK_SHOWN | RENDER_TASK_MOVED;
    RenderTask_BuildMatrix(layout, 0x4A, task, 0);
}

int FieldScreen_IsFadeDone(void)
{
    Script *script = (Script *)Field_GetScript();
    if (script) {
        RenderTask *tasks = script->owner->tasks;
        if (tasks[0x4A].color.flags & (1 << TASK_COLOR_FADE)) {
            RenderTask *task = &tasks[0x4A];
            return task->color.time == (task->color.duration << 8);
        }
    }
    return 1;
}

struct FieldScreenTask {
    char pad0[0x50];
    Script script;
};

void FieldScreen_StartFieldFade(int fromColor, int toColor, int duration)
{
    struct FieldScene *scene = (FieldScene *)Field_Get();
    struct MobLayout *layout;
    struct RenderTask *task;
    if (!scene)
        return;
    if (!scene->screenTask)
        return;
    layout = (MobLayout *)&((FieldScreenTask *)scene->screenTask)->script;
    task = ((Script *)layout->parentScript)->tasks;
    RenderTask_Clear(task);
    task->type = RENDER_TASK_IMAGE;
    task->param = (void *)0x1E0;
    task->param2 = 0x110;
    task->position[0].current = 240.0f;
    task->position[0].base = 240.0f;
    task->position[1].current = 136.0f;
    task->position[1].base = 136.0f;
    task->position[0].flags |= TASK_TRACK_USED;
    task->position[1].flags |= TASK_TRACK_USED;
    task->color.from.word = fromColor;
    task->color.to.word = toColor;
    task->color.duration = duration;
    task->color.time = 0;
    task->color.current.word = task->color.from.word;
    task->priority = 0xF;
    task->color.flags |= 1 << TASK_COLOR_FADE;
    task->flags |= RENDER_TASK_SHOWN | RENDER_TASK_MOVED;
    RenderTask_BuildMatrix(layout, 0, task, 0);
}

int FieldScreen_IsFieldFadeDone(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    FieldScreenTask *screenTask;
    Script *script;
    if (!scene)
        return 1;
    screenTask = (FieldScreenTask *)scene->screenTask;
    if (!screenTask)
        return 1;
    script = &screenTask->script;
    if (script) {
        RenderTask *task = script->owner->tasks;
        if (task->color.flags & (1 << TASK_COLOR_FADE))
            return task->color.time == (task->color.duration << 8);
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
        offset = VRAM_FRAME1;
    return offset;
}

static inline int Back(void)
{
    return Off(Index());
}

void FieldScreen_SaveOrRestore(unsigned char restore)
{
    ScreenFilter *screenFilter = (ScreenFilter *)ScreenFilter_Get();
    FieldWave *fieldWave = (FieldWave *)BgField_GetWave();
    FieldFog *fog = (FieldFog *)BgField_GetFog();
    if (!restore) {
        g_SavedFieldState.wave.on = fieldWave->on;
        g_SavedFieldState.wave.amplitude = fieldWave->amplitude;
        g_SavedFieldState.wave.speed = fieldWave->speed;
        g_SavedFieldState.wave.phase = fieldWave->phase;
        g_SavedFieldState.wave.step = fieldWave->step;
        g_SavedFieldState.wave.color = fieldWave->color;
        g_SavedFieldState.wave.fade = fieldWave->fade;
        g_SavedFieldState.wave.steps = fieldWave->steps;
        g_SavedFieldState.fog.on = fog->on;
        g_SavedFieldState.fog.color = fog->color;
        g_SavedFieldState.fog.near = fog->near;
        g_SavedFieldState.fog.far = fog->far;
        g_SavedFieldState.fog.f10 = fog->f10;
        g_SavedFieldState.bloomOn = g_GameState.screenParams[0];
        g_SavedFieldState.bloomBrightness = g_GameState.screenParams[1];
        g_SavedFieldState.bloomSmoothing = g_GameState.screenParams[2];
        g_SavedFieldState.bloomAlpha = g_GameState.screenParams[3];
        g_SavedScreenFilter.enabled = screenFilter->enabled;
        g_SavedScreenFilter.blend = screenFilter->blend;
        memcpy(g_SavedScreenFilter.colors, screenFilter->colors, sizeof(screenFilter->colors));
    } else {
        // Original bug: the saved colors of the filter are never put back.
        screenFilter->enabled = g_SavedScreenFilter.enabled;
        screenFilter->blend = g_SavedScreenFilter.blend;
        fieldWave->on = g_SavedFieldState.wave.on;
        fieldWave->amplitude = g_SavedFieldState.wave.amplitude;
        fieldWave->speed = g_SavedFieldState.wave.speed;
        fieldWave->phase = g_SavedFieldState.wave.phase;
        fieldWave->step = g_SavedFieldState.wave.step;
        fieldWave->color = g_SavedFieldState.wave.color;
        fieldWave->fade = g_SavedFieldState.wave.fade;
        fieldWave->steps = g_SavedFieldState.wave.steps;
        fog->on = g_SavedFieldState.fog.on;
        fog->color = g_SavedFieldState.fog.color;
        fog->near = g_SavedFieldState.fog.near;
        fog->far = g_SavedFieldState.fog.far;
        fog->f10 = g_SavedFieldState.fog.f10;
        g_GameState.screenParams[0] = g_SavedFieldState.bloomOn;
        g_GameState.screenParams[1] = g_SavedFieldState.bloomBrightness;
        g_GameState.screenParams[2] = g_SavedFieldState.bloomSmoothing;
        g_GameState.screenParams[3] = g_SavedFieldState.bloomAlpha;
    }
}

FORCE_INLINE void SetCopyState()
{
    sceGuDisable(GU_CULL_FACE);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuScissor(0, 0, 0x100, 0x100);
    sceGuEnable(GU_TEXTURE);
    sceGuDisable(GU_DITHER);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuDisable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuClear(GU_CLEAR_COLOR);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
}

FORCE_INLINE void DrawScreenCopy()
{
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
    Rect(vertex, 0.0f, 0.0f, 256.0f, 256.0f);
    for (int i = 0; i < 4; i++)
        vertex[i].color = -1;
    SetUv(&vertex[0], 0.0f, 0.0f);
    SetUv(&vertex[1], 480.0f, 0.0f);
    SetUv(&vertex[2], 0.0f, 272.0f);
    SetUv(&vertex[3], 480.0f, 272.0f);
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
}

FORCE_INLINE void DrawFlash()
{
    sceGuDisable(GU_TEXTURE);
    sceGuBlendFunc(GU_SUBTRACT, GU_SRC_ALPHA, GU_OTHER_COLOR, 0, 0);
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
    Rect(vertex, 0.0f, 0.0f, 480.0f, 272.0f);
    for (int i = 0; i < 4; i++) {
        vertex[i].u = 0.0f;
        vertex[i].v = 0.0f;
        vertex[i].color = -1;
    }
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
    sceGuEnable(GU_TEXTURE);
}

FORCE_INLINE void SetWaveState()
{
    sceGuTexImage(0, 0x100, 0x100, 0x100, (void *)((UAddr)sceGeEdramGetAddr() + VRAM_WORK));
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuEnable(GU_TEXTURE);
    sceGuEnable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_CULL_FACE);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    sceGuEnable(GU_DITHER);
    sceGuDepthMask(1);
}

FORCE_INLINE void ClampU(TexColorVertex *vertex)
{
    if (vertex->u < 0.0f)
        vertex->u = 0.0f;
    if (!(vertex->u <= 256.0f))
        vertex->u = 256.0f;
}

void FieldScreen_DrawWave(void)
{
    FieldWave *fieldWave = (FieldWave *)BgField_GetWave();
    Addr status, phase, scroll;
    float cur, prev, ampStep, y, base;
    if (!fieldWave->on)
        return;
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)VRAM_WORK, 0x100);
    SetCopyState();
    char *vram = (char *)sceGeEdramGetAddr();
    int back = Back();
    sceGuTexImage(0, 0x200, 0x200, 0x200, back + vram);
    {
        DrawScreenCopy();
    }
    scroll = Back();
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)scroll, 0x200);
    sceGuScissor(0, 0, 480, 272);
    sceGuDepthBuffer((void *)VRAM_DEPTH, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    status = (Addr)sceGuGetAllStatus();
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    sceGuDisable(GU_CULL_FACE);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    SetWaveState();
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
            ClampU(&q[0]);
            q[0].v = t;
            q[1].u = u + Vfpu_Sinf((base + row * fieldWave->speed) * 0.017453292f) * cur;
            ClampU(&q[1]);
            q[1].v = q[0].v + 30.117647f;
            x += 32.0f;
        }
        prev = cur;
        cur = ampStep + cur;
        if (fieldWave->amplitude < cur)
            cur = fieldWave->amplitude;
        cur *= fieldWave->fade;
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 32, 0, vertex);
        y += 32.0f;
        scroll = (int)(row * fieldWave->speed);
    }
    if (fieldWave->flash) {
        DrawFlash();
    }
    sceGuDepthMask(0);
    sceGuSetAllStatus((void *)status);
    sceGuEnable(GU_DEPTH_TEST);
}

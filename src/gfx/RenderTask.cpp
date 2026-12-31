#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/render_task.h"
#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_camera.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/mob_task_funcs.h"
#include "game/name_plate_funcs.h"
#include "game/name_plate_globals.h"
#include "game/panel_surface.h"
#include "game/rect.h"
#include "game/render_task_funcs.h"
#include "game/script_state.h"
#include "game/skill_icon_funcs.h"
#include "game/surface_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_task_funcs.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/gfx_cmd.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern int g_NameIconReady;
extern Surface g_NameIconSurface;
extern int g_NameIconId;
extern int D_08A2A37C[UNSIZED];
void __record_needed_destruction(void *);
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, Addr, Addr);
void Text_DrawTwoColor(float, float, float, float, int, int, const char *, int, unsigned int, unsigned int, int,
    unsigned int, int, int, Addr, Addr);
extern REF_FUNCTION(int, g_RenderTaskDrawers[1], (MobLayout *, RenderTask *));
}

void RenderTask_Clear(void *renderTask)
{
    int i;
    RenderTask *posTask;
    RenderTask *scaleTask;
    RenderTask *rotTask;

    int none = -1;
    ((RenderTask *)renderTask)->flags = 0;
    ((RenderTask *)renderTask)->frame = none;
    ((RenderTask *)renderTask)->blend = 0;
    ((RenderTask *)renderTask)->color.current.word = none;
    ((RenderTask *)renderTask)->color.flags = 0;
    ((RenderTask *)renderTask)->parent = none;
    ((RenderTask *)renderTask)->f18 = 0;
    ((RenderTask *)renderTask)->type = none;
    ((RenderTask *)renderTask)->priority = 0;
    ((RenderTask *)renderTask)->param = 0;
    ((RenderTask *)renderTask)->param2 = 0;
    ((RenderTask *)renderTask)->param3 = 0;
    ((RenderTask *)renderTask)->link = 0;
    ((RenderTask *)renderTask)->data = 0;
    ((RenderTask *)renderTask)->flip = 0;
    i = 0;
    posTask = (RenderTask *)renderTask;
    scaleTask = (RenderTask *)renderTask;
    rotTask = (RenderTask *)renderTask;
    do {
        ((RenderTask *)renderTask)->position[i].flags = 0;
        ((RenderTask *)renderTask)->position[i].current = 0.0f;
        ((RenderTask *)renderTask)->position[i].base = 0.0f;
        ((RenderTask *)renderTask)->scale[i].flags = 0;
        ((RenderTask *)renderTask)->scale[i].current = 100.0f;
        ((RenderTask *)renderTask)->scale[i].base = 100.0f;
        ((RenderTask *)renderTask)->rotation[i].flags = 0;
        ((RenderTask *)renderTask)->rotation[i].current = 0.0f;
        ((RenderTask *)renderTask)->rotation[i].base = 0.0f;
        ((RenderTask *)renderTask)->wave[i].flags = 0;
        i += 1;
    } while (i < 3);
    Vfpu_Mat4Identity(&((RenderTask *)renderTask)->matrix);
}

void RenderTask_AnimatePos(Script *script, int partIndex, int axis, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].from =
        ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].current;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].flags &= ~TASK_MOVE_ALL;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].flags |= (1 << bit) | TASK_TRACK_USED;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= RENDER_TASK_SHOWN;
}

void RenderTask_AnimateScale(Script *script, int partIndex, int axis, int from, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].from = from;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].flags &= ~TASK_SCALE_ALL;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].flags |= (1 << bit) | TASK_TRACK_USED;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= RENDER_TASK_SHOWN;
}

void RenderTask_AnimateRot(Script *script, int partIndex, int axis, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].from =
        ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].current;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].flags &= ~TASK_ROTATE_ALL;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].flags |= (1 << bit) | TASK_TRACK_USED;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= RENDER_TASK_SHOWN;
}

void RenderTask_StartWave(
    Script *script, int partIndex, int axis, int amplitude, int damping, int speed, int angle, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].amplitude = amplitude;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].damping = damping / 100.0f;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].speed = speed;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].angle = angle;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].flags &= ~TASK_WAVE_ALL;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].flags |= (1 << bit) | TASK_TRACK_USED;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= RENDER_TASK_SHOWN;
}

void RenderTask_DrawAll(Addr layoutPtr)
{
    int i;
    int offset;

    i = 0;
    if (i < ((MobLayout *)layoutPtr)->count) {
        offset = 0;
        do {
            RenderTask *task = (RenderTask *)((char *)((MobLayout *)layoutPtr)->parts + offset);
            if (task->flags & RENDER_TASK_SHOWN) {
                RenderTask_Draw((MobLayout *)layoutPtr, task);
            }
            i += 1;
            offset += sizeof(RenderTask);
        } while (i < ((MobLayout *)layoutPtr)->count);
    }
}

inline void Scale(Mat4A *o, Mat4A *a, Vec4A *v)
{
    Mat4A q;
    Vfpu_Mat4Identity(&q);
    q.m[0] = v->x;
    q.m[5] = v->y;
    q.m[10] = v->z;
    Vfpu_Mat4Mul(o, a, &q);
}

void RenderTask_BuildMatrix(MobLayout *mobLayout, int i, RenderTask *renderTask, Mat4A *parentMatrix)
{
    Vec4A v;
    Mat4A matrix;
    float pos[3], scale[3], rot[3];
    int k;
    Vfpu_Mat4Identity(&matrix);
    for (k = 0; k < 3; k++) {
        pos[k] = renderTask->position[k].current;
        scale[k] = renderTask->scale[k].current / 100.0f;
        rot[k] = renderTask->rotation[k].current;
    }
    if ((renderTask->type & 0xFFFF) == RENDER_TASK_LAYOUT) {
        renderTask->flags &= ~RENDER_TASK_KEY_APPLIED;
        if (!Layout_GetPartOffset(mobLayout, i, renderTask, pos, scale, rot))
            return;
        renderTask->flags |= RENDER_TASK_KEY_APPLIED;
    }
    for (k = 0; k < 3; k++) {
        TaskWave *wave = &renderTask->wave[k];
        int flags = wave->flags;
        for (int j = 0; j < 3; j++, flags >>= 1) {
            if (!(flags & 1))
                continue;
            switch (j) {
            case TASK_WAVE_POSITION:
                pos[k] += wave->current;
                break;
            case TASK_WAVE_SCALE:
                scale[k] += wave->current / 100.0f;
                break;
            case TASK_WAVE_ROTATION:
                rot[k] += wave->current;
                break;
            }
        }
    }
    if (renderTask->rotation[1].flags & TASK_TRACK_USED)
        sceVfpuMatrix4RotY(&matrix, &matrix, rot[1] * 0.017453292f);
    if (renderTask->rotation[0].flags & TASK_TRACK_USED)
        sceVfpuMatrix4RotX(&matrix, &matrix, rot[0] * 0.017453292f);
    if (renderTask->rotation[2].flags & TASK_TRACK_USED)
        sceVfpuMatrix4RotZ(&matrix, &matrix, rot[2] * 0.017453292f);
    if ((renderTask->scale[0].flags | renderTask->scale[1].flags | renderTask->scale[2].flags) & TASK_TRACK_USED) {
        v.x = scale[0];
        v.y = scale[1];
        v.z = scale[2];
        v.w = 1.0f;
        Scale(&matrix, &matrix, &v);
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    Vfpu_Mat4Translate(&matrix, &matrix, &v);
    if (parentMatrix) {
        Mat4A c;
        memcpy(&c, parentMatrix, 0x40);
        Vfpu_Mat4Mul(&matrix, &matrix, &c);
    }
    if (renderTask->parent != -1) {
        Mat4A c;
        RenderTask *task = &((RenderTask *)mobLayout->parts)[renderTask->parent];
        memcpy(&c, ((Mat4A *)&task->matrix), 0x40);
        Vfpu_Mat4Mul(&matrix, &c, &matrix);
    } else if ((mobLayout->flags & SCRIPT_HAS_MATRIX) && !(renderTask->flags & RENDER_TASK_NO_LAYOUT_MATRIX)) {
        Mat4A c;
        memcpy(&c, ((Mat4A *)&mobLayout->matrix), 0x40);
        Vfpu_Mat4Mul(&matrix, &c, &matrix);
    }
    memcpy(((Mat4A *)&renderTask->matrix), &matrix, 0x40);
    renderTask->position[0].base = renderTask->matrix.m[12];
    renderTask->position[1].base = renderTask->matrix.m[13];
    renderTask->position[2].base = renderTask->matrix.m[14];
    renderTask->scale[0].base = scale[0];
    renderTask->scale[1].base = scale[1];
    renderTask->scale[2].base = scale[2];
}

#define LERPC(k, A, B) c->current.k = c->A.k + (c->B.k - c->A.k) / (float)total * c->time;
#define LERP4(A, B) LERPC(r, A, B) LERPC(g, A, B) LERPC(b, A, B) LERPC(a, A, B)
#define LINEAR(t, bit)                                                                                                 \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int total = t->duration << 8;                                                                                  \
        if (t->time >= total) {                                                                                        \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else                                                                                                         \
            t->current = t->from + (t->to - t->from) / (float)total * (float)t->time;                                  \
        e->flags |= RENDER_TASK_MOVED;                                                                                 \
    }
#define EASEIN(t, bit)                                                                                                 \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int time = t->time, total = t->duration << 8;                                                                  \
        if (time >= total) {                                                                                           \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else {                                                                                                       \
            time *= time;                                                                                              \
            total *= total;                                                                                            \
            while (time > 0x40000) {                                                                                   \
                time /= 2;                                                                                             \
                total /= 2;                                                                                            \
            }                                                                                                          \
            t->current = t->from + (t->to - t->from) * (float)time / (float)total;                                     \
        }                                                                                                              \
        e->flags |= RENDER_TASK_MOVED;                                                                                 \
    }
#define EASEOUT(t, bit)                                                                                                \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int time = t->time, total = t->duration << 8;                                                                  \
        if (time >= total) {                                                                                           \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else {                                                                                                       \
            time = total - time;                                                                                       \
            time *= time;                                                                                              \
            total *= total;                                                                                            \
            while (time > 0x40000) {                                                                                   \
                time /= 2;                                                                                             \
                total /= 2;                                                                                            \
            }                                                                                                          \
            t->current = t->to + (t->from - t->to) * (float)time / (float)total;                                       \
        }                                                                                                              \
        e->flags |= RENDER_TASK_MOVED;                                                                                 \
    }

static inline float Wrap(float a)
{
    return a > 180.0f ? a - 360.0f : a < -180.0f ? a + 360.0f : a;
}

static inline float Fix(int step)
{
    return (float)step / 256.0f;
}

FORCE_INLINE void UpdateText(MobLayout *o, RenderTask *e)
{
    switch (e->type & 0xFFFF) {
    case RENDER_TASK_DIALOG_TEXT:
    case RENDER_TASK_HIDDEN_TEXT:
        TextTask_Update(o, e);
        break;
    case RENDER_TASK_LAYOUT:
        e->flags |= RENDER_TASK_MOVED;
        break;
    }
}

FORCE_INLINE void UpdateMob(MobLayout *o, RenderTask *e)
{
    switch (e->type & 0xFFFF) {
    case RENDER_TASK_MOB:
    case RENDER_TASK_MOB_UNUSED1:
    case RENDER_TASK_MOB_UNUSED2:
    case RENDER_TASK_DIALOG_MOB:
        MobTask_Update(o, (MobPart *)e);
        break;
    }
}

FORCE_INLINE void SwingWave(MobLayout *o, RenderTask *e, TaskWave *wave)
{
    float dt = (float)o->speed / 256.0f;
    wave->current = wave->amplitude * sinf(wave->angle * 0.017453292f);
    wave->angle += wave->speed * dt;
    wave->amplitude -= dt * (wave->amplitude - wave->amplitude * wave->damping);
    e->flags |= RENDER_TASK_MOVED;
}

FORCE_INLINE void LoopTrack(MobLayout *o, RenderTask *e, TaskPosTrack *track)
{
    track->current += track->offset * Fix(o->speed);
    if (track->current <= track->from)
        track->current += track->to - track->from;
    if (track->current > track->to)
        track->current += track->from - track->to;
    e->flags |= RENDER_TASK_MOVED;
}

FORCE_INLINE void StepRotation(MobLayout *o, RenderTask *e, TaskTrack *track, int j)
{
    switch (j) {
    case TASK_ROTATE_SPIN:
        track->current += track->from * Fix(o->speed);
        track->current = Wrap(track->current);
        e->flags |= RENDER_TASK_MOVED;
        break;
    case TASK_ROTATE_LINEAR:
        LINEAR(track, 1 << TASK_ROTATE_LINEAR);
        break;
    case TASK_ROTATE_EASE_IN:
        EASEIN(track, 1 << TASK_ROTATE_EASE_IN);
        break;
    case TASK_ROTATE_EASE_OUT:
        EASEOUT(track, 1 << TASK_ROTATE_EASE_OUT);
        break;
    }
}

FORCE_INLINE void StepScale(MobLayout *o, RenderTask *e, TaskTrack *track, int j)
{
    switch (j) {
    case TASK_SCALE_LINEAR:
        LINEAR(track, 1 << TASK_SCALE_LINEAR);
        break;
    case TASK_SCALE_EASE_IN:
        EASEIN(track, 1 << TASK_SCALE_EASE_IN);
        break;
    case TASK_SCALE_EASE_OUT:
        EASEOUT(track, 1 << TASK_SCALE_EASE_OUT);
        break;
    }
}

FORCE_INLINE void StepPosition(MobLayout *o, RenderTask *e, TaskPosTrack *track, int j)
{
    switch (j) {
    case TASK_MOVE_LINEAR:
        LINEAR(track, 1 << TASK_MOVE_LINEAR);
        break;
    case TASK_MOVE_EASE_IN:
        EASEIN(track, 1 << TASK_MOVE_EASE_IN);
        break;
    case TASK_MOVE_EASE_OUT:
        EASEOUT(track, 1 << TASK_MOVE_EASE_OUT);
        break;
    case TASK_MOVE_LOOP:
        LoopTrack(o, e, track);
        break;
    case TASK_MOVE_SLIDE:
        track->current += track->offset * Fix(o->speed);
        e->flags |= RENDER_TASK_MOVED;
        break;
    }
}

FORCE_INLINE void BlinkToEnd(MobLayout *o, TaskColor *c)
{
    c->time += o->speed;
    int total = c->duration << 8;
    if (c->time < total) {
        LERP4(from, to)
    } else {
        c->time = 0;
        c->current.word = c->to.word;
        c->flags &= ~(1 << TASK_COLOR_BLINK_TO_END);
        c->flags |= 1 << TASK_COLOR_BLINK_TO_START;
    }
}

FORCE_INLINE void BlinkToStart(MobLayout *o, TaskColor *c)
{
    c->time += o->speed;
    int total = c->duration << 8;
    if (c->time < total) {
        LERP4(to, from)
    } else {
        c->time = 0;
        c->current.word = c->from.word;
        c->flags &= ~(1 << TASK_COLOR_BLINK_TO_START);
        c->flags |= 1 << TASK_COLOR_BLINK_TO_END;
    }
}

void RenderTask_UpdateAll(MobLayout *o)
{
    for (int i = 0; i < o->count; i++) {
        RenderTask *e = &((RenderTask *)o->parts)[i];
        if (!(e->flags & RENDER_TASK_SHOWN))
            continue;
        int j, k, bits;
        TaskColor *c = &e->color;
        bits = c->flags;
        for (j = 0; j < 4; j++) {
            if (bits & 1)
                switch (j) {
                case TASK_COLOR_FADE:
                case TASK_COLOR_FADE_THEN_CLEAR: {
                    c->time += o->speed;
                    int total = c->duration << 8;
                    if (c->time < total) {
                        LERP4(from, to)
                    } else if (j == TASK_COLOR_FADE_THEN_CLEAR) {
                        RenderTask_Clear(e);
                        continue;
                    } else {
                        c->current.word = c->to.word;
                        c->flags &= ~(1 << TASK_COLOR_FADE);
                    }
                    break;
                }
                case TASK_COLOR_BLINK_TO_END: {
                    BlinkToEnd(o, c);
                    break;
                }
                case TASK_COLOR_BLINK_TO_START: {
                    BlinkToStart(o, c);
                    break;
                }
                }
            bits >>= 1;
        }
        for (k = 0; k < 3; k++) {
            TaskPosTrack *track = &e->position[k];
            bits = track->flags;
            for (j = 0; j < 6; j++) {
                if (bits & 1)
                    StepPosition(o, e, track, j);
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *track = &e->scale[k];
            bits = track->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    StepScale(o, e, track, j);
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *track = &e->rotation[k];
            bits = track->flags;
            for (j = 0; j < 4; j++) {
                if (bits & 1)
                    StepRotation(o, e, track, j);
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskWave *wave = &e->wave[k];
            bits = wave->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    switch (j) {
                    case TASK_WAVE_POSITION:
                    case TASK_WAVE_SCALE:
                    case TASK_WAVE_ROTATION: {
                        SwingWave(o, e, wave);
                        break;
                    }
                    }
                bits >>= 1;
            }
        }
        UpdateText(o, e);
        if (e->parent != -1)
            e->flags |= RENDER_TASK_MOVED;
        if (e->flags & RENDER_TASK_MOVED) {
            RenderTask_BuildMatrix(o, i, e, 0);
            e->flags &= ~RENDER_TASK_MOVED;
        }
        UpdateMob(o, e);
    }
}

int RenderTask_DrawText(MobLayout *mobLayout, RenderTask *task)
{
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        Text_Draw(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, -1, -1,
            (const char *)task->data, 0, task->color.current.word, task->blend, 0x200000, mobLayout->layer,
            task->priority, 0, 0);
    }
    return r;
}

int RenderTask_SetScissor(MobLayout *mobLayout, RenderTask *item)
{
    Rect rect;
    Rect *src = (Rect *)item->data;
    rect.x = src->x;
    rect.y = src->y;
    rect.w = src->w;
    rect.h = src->h;
    float x = item->position[0].base;
    float y = item->position[1].base;
    GfxCmd_PushScissor(x, y, &rect, mobLayout->layer, item->priority);
    return 1;
}

int RenderTask_DrawType11Stub(void)
{
    return 1;
}

int RenderTask_DrawMob(int mobLayout, RenderTask *renderTask)
{
    int r = 1;
    unsigned long data;
    data = ((Addr)renderTask->data);
    if (renderTask->frame != (-1)) {
        if (1) {
            Mob_Draw((Script *)data, 0.0f, 0.0f, 0);
        }
    }
    return r;
}

int RenderTask_GetMobId(RenderTask *task)
{
    return *(int *)task->data;
}

int RenderTask_DrawType12Stub(void)
{
    return 1;
}

int RenderTask_DrawType13Stub(void)
{
    return 1;
}

int RenderTask_DrawType19Stub(void)
{
    return 1;
}

int RenderTask_DrawType20Stub(void)
{
    return 1;
}

int RenderTask_DrawType14Stub(void)
{
    return 1;
}

int RenderTask_DrawType15Stub(void)
{
    return 1;
}

int RenderTask_DrawType16Stub(void)
{
    return 1;
}

int RenderTask_DrawType17Stub(void)
{
    return 1;
}

int RenderTask_DrawType18Stub(void)
{
    return 1;
}

int RenderTask_DrawType21Stub(void)
{
    return 1;
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))

int RenderTask_DrawDialogMob(void *o, RenderTask *renderTask)
{
    MobLayout *layout = (MobLayout *)renderTask->data;
    int r = 1;
    int i;
    int maxLayer;
    int textLayer, frameLayer;
    if (renderTask->frame == -1)
        return r;
    maxLayer = 0;
    textLayer = DialogBox_GetTextLayer();
    frameLayer = DialogBox_GetFrameLayer();
    if (textLayer > 0)
        maxLayer = MAX(maxLayer, textLayer);
    if (frameLayer > 0)
        maxLayer = MAX(maxLayer, frameLayer);
    layout->layer = maxLayer;
    for (i = 0; i < layout->count; i++)
        ((RenderTask *)layout->parts)[i].priority = 8;
    Mob_Draw((Script *)layout, 0.0f, 0.0f, 0);
    return r;
}

int RenderTask_DrawType23Stub(void)
{
    return 0;
}

int RenderTask_DrawType24Stub(void)
{
    return 1;
}

void RenderTask_DrawLayout(void *mobLayout, void *mobPart)
{
    Layout_DrawFrame((MobLayout *)mobLayout, (MobPart *)mobPart, 0, 0, 0.0f, 0.0f);
}

static __inline void Draw(MobLayout *layout, RenderTask *item, TexColorVertex *vertex)
{
    if (g_DialogTextLayer < 0)
        Gfx_DrawPoly(vertex, 0.0f, 0.0f, item->blend, item->flip, item->frame, layout->layer, item->priority);
    else
        Gfx_DrawPoly(vertex, 0.0f, 0.0f, item->blend, item->flip, item->frame, g_DialogTextLayer, item->priority);
}

int RenderTask_DrawImage(MobLayout *mobLayout, RenderTask *item)
{
    Vec4A point;
    Mat4A matrix;
    TexColorVertex verts[4];
    int r = 1;
    int i, j;
    if (item->color.current.a) {
        memcpy(&matrix, &item->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, item);
        if (item->frame == GFX_TEXTURE_PRIM_FILTER) {
            float step = 17.066668f;
            verts[0].z = 0.0f;
            verts[1].z = 0.0f;
            verts[2].z = 0.0f;
            verts[3].z = 0.0f;
            for (i = 0; i < 4; i++)
                verts[i].color = item->color.current.word;
            for (i = 0; i < 15; i++) {
                float x = (float)(i * 32);
                verts[0].x = x;
                verts[0].y = 0.0f;
                verts[1].x = verts[0].x + 32.0f;
                verts[1].y = 0.0f;
                verts[2].x = x;
                verts[2].y = 272.0f;
                verts[3].x = verts[2].x + 32.0f;
                verts[3].y = 272.0f;
                float u = (float)i * step;
                verts[0].u = u;
                verts[0].v = 0.0f;
                verts[1].u = verts[0].u + step;
                verts[1].v = 0.0f;
                verts[2].u = u;
                verts[2].v = 128.0f;
                verts[3].u = verts[2].u + step;
                verts[3].v = 128.0f;
                Draw(mobLayout, item, verts);
            }
        } else {
            float halfWidth = (float)((Addr)item->param >> 1);
            float halfHeight = (float)(item->param2 >> 1);
            point.x = -halfWidth;
            point.y = -halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[0].x = point.x;
            verts[0].y = point.y;
            verts[0].z = point.z;
            point.x = halfWidth;
            point.y = -halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[1].x = point.x;
            verts[1].y = point.y;
            verts[1].z = point.z;
            point.x = -halfWidth;
            point.y = halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[2].x = point.x;
            verts[2].y = point.y;
            verts[2].z = point.z;
            point.x = halfWidth;
            point.y = halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[3].x = point.x;
            verts[3].y = point.y;
            verts[3].z = point.z;
            for (i = 0; i < 4; i++)
                verts[i].color = item->color.current.word;
            verts[0].u = 0.0f;
            verts[0].v = 0.0f;
            verts[1].u = 480.0f;
            verts[1].v = 0.0f;
            verts[2].u = 0.0f;
            verts[2].v = 272.0f;
            verts[3].u = 480.0f;
            verts[3].v = 272.0f;
            Draw(mobLayout, item, verts);
        }
    }
    return r;
}

static inline void SetPrio(Surface *surface, int layer)
{
    surface->layer = layer;
}

int RenderTask_DrawNameIcon(MobLayout *layout, RenderTask *renderTask)
{
    const char *name = (const char *)renderTask->data;
    int r = 1;
    if (!name || ((MobPart *)layout->parts)[(Addr)renderTask->param].frame == -1)
        return r;
    {
        MobPart *part = &((MobPart *)((MobLayout *)LayoutRes_Get(0x20, 1))->parts)[renderTask->param2];
        if (!part->color.rgba[3])
            return r;
        {
            void *skillIcon = (void *)SkillIcon_Get();
            if (skillIcon)
                SkillIcon_RequestFromNamePlate((SkillIcon *)skillIcon);
            int id = NamePlate_FindIconId(name);
            if (id != -1)
                g_NameIconId = id;
            SurfacePos pos;
            float x = part->mtx[12], y = part->mtx[13];
            pos.x = x;
            pos.y = y;
            if (!g_NameIconReady) {
                g_NameIconReady = r;
                Surface_CtorWithImage(
                    &g_NameIconSurface, &pos, g_NameIconId, part->color.word, part->priority + 1, true);
                __record_needed_destruction(D_08A2A37C);
            }
            g_NameIconSurface.pos = pos;
            Surface_SetResource(&g_NameIconSurface, g_NameIconId);
            g_NameIconSurface.color = part->color.word;
            if (g_NamePlateLayer < 0)
                SetPrio(&g_NameIconSurface, 0);
            else
                SetPrio(&g_NameIconSurface, g_NamePlateLayer);
            Surface_Draw(&g_NameIconSurface);
        }
    }
    return r;
}

int RenderTask_DrawNameText(MobLayout *mobLayout, RenderTask *renderTask)
{
    const char *text = ((const char *)renderTask->data);
    if (text && ((MobPart *)mobLayout->parts)[(Addr)renderTask->param].frame != -1) {
        MobPart *part = &((MobPart *)((MobLayout *)LayoutRes_Get(0x24, 1))->parts)[renderTask->param2];
        if (part->color.rgba[3]) {
            Text_Draw(part->mtx[12], part->mtx[13] + 17.0f, part->baseScaleX, part->baseScaleY, -1, -1, text, 5,
                part->color.word, part->blend, 0x200000, mobLayout->layer, part->priority + 1, 0, 0);
        }
    }
    return 1;
}

static __inline Vec2A V2_Sub(float ax, float ay, float bx, float by)
{
    Vec2A r;
    r.x = ax - bx;
    r.y = ay - by;
    return r;
}

void RenderTask_ApplyCamera(Mat4A *matrix, RenderTask *task)
{
    if (task->flags & RENDER_TASK_USES_CAMERA) {
        Vec2A d;
        LayoutCamera *camera = (LayoutCamera *)g_LayoutCamera;
        float x = matrix->m[12];
        d = V2_Sub(x, matrix->m[13], camera->pos.x, camera->pos.y);
        matrix->m[12] = d.x;
        matrix->m[13] = d.y;
        if (((LayoutCamera *)g_LayoutCamera)->scale != 1.0f)
            Vfpu_Mat4Mul(matrix, ((Mat4A *)&g_LayoutCameraMatrix), matrix);
        task->position[0].base = matrix->m[12];
        task->position[1].base = matrix->m[13];
        task->position[2].base = matrix->m[14];
    }
}

int RenderTask_DrawText2Color(MobLayout *mobLayout, RenderTask *task)
{
    int r = 1;
    if (task->color.current.a) {
        LayoutColor c1, c2;
        Mat4A matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, task);
        c1.word = (UAddr)task->param;
        c2.word = (unsigned int)task->param2;
        c1.a = task->color.current.a;
        c2.a = task->color.current.a;
        Text_DrawTwoColor(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, -1, -1,
            (const char *)task->data, 0, c1.word, c2.word, task->blend, 0x200000, mobLayout->layer, task->priority, 0,
            0);
    }
    return r;
}

int RenderTask_DrawScreenFrame(MobLayout *mobLayout, MobPart *mobPart)
{
    TexColorVertex verts[4];
    if (mobPart->color.rgba[3] == 0) {
        return 1;
    }
#ifdef CCC_PORT
    WidePlace around(LABEL_AROUND);
#endif
    int layer = 0;
    unsigned int bgB, bgG, bgR;
    unsigned int brdB, brdG, brdR;
    if (mobPart->childOffsetY == 0) {
        bgB = 0xA0000;
        bgG = 0x600;
        bgR = 0x3;
        brdB = 0x820000;
        brdG = 0x8900;
        brdR = 0x13;
    } else {
        bgB = 0xA0000;
        bgG = 0x0;
        bgR = 0x8;
        brdB = 0x280000;
        brdG = 0x2800;
        brdR = 0xBC;
    }
    layer = mobLayout->layer;
    if (g_DialogWindowLayer >= 0) {
        layer = g_DialogWindowLayer;
    }
    int i;
    for (i = 0; i < 4; i++) {
        verts[i].u = 0.0f;
        verts[i].v = 0.0f;
        verts[i].z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        verts[i].color =
            (((unsigned int)(int)((float)mobPart->color.rgba[3] * 204.0f / 255.0f) << 24) | bgB) | (bgG | bgR);
    }
    verts[0].x = 3.0f;
    verts[0].y = 3.0f;
    verts[1].x = 477.0f;
    verts[1].y = 3.0f;
    verts[2].x = 3.0f;
    verts[2].y = 269.0f;
    verts[3].x = 477.0f;
    verts[3].y = 269.0f;
    Gfx_DrawPoly(verts, 0.0f, 0.0f, mobPart->blend, mobPart->flip, -1, layer, mobPart->priority);
    for (i = 0; i < 4; i++) {
        verts[i].color =
            (((unsigned int)(int)((float)mobPart->color.rgba[3] * 255.0f / 255.0f) << 24) | brdB) | (brdG | brdR);
    }
    verts[0].x = 0.0f;
    verts[0].y = 0.0f;
    verts[1].x = 3.0f;
    verts[1].y = 0.0f;
    verts[2].x = 0.0f;
    verts[2].y = 272.0f;
    verts[3].x = 3.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(verts, 0.0f, 0.0f, GFX_BLEND_ADD, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 3.0f;
    verts[0].y = 0.0f;
    verts[1].x = 477.0f;
    verts[1].y = 0.0f;
    verts[2].x = 3.0f;
    verts[2].y = 3.0f;
    verts[3].x = 477.0f;
    verts[3].y = 3.0f;
    Gfx_DrawPoly(verts, 0.0f, 0.0f, GFX_BLEND_ADD, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 477.0f;
    verts[0].y = 0.0f;
    verts[1].x = 480.0f;
    verts[1].y = 0.0f;
    verts[2].x = 477.0f;
    verts[2].y = 272.0f;
    verts[3].x = 480.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(verts, 0.0f, 0.0f, GFX_BLEND_ADD, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 3.0f;
    verts[0].y = 269.0f;
    verts[1].x = 477.0f;
    verts[1].y = 269.0f;
    verts[2].x = 3.0f;
    verts[2].y = 272.0f;
    verts[3].x = 477.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(verts, 0.0f, 0.0f, GFX_BLEND_ADD, mobPart->flip, -1, layer, mobPart->priority);
    SkillIcon *skillIcon = (SkillIcon *)SkillIcon_Get();
    if (skillIcon) {
        SkillIcon_RequestFromFrame(skillIcon);
    }
    return 1;
}

void RenderTask_Draw(MobLayout *mobLayout, RenderTask *element)
{
#ifdef CCC_PORT
    WidePlace place(Wide_FindPlace(mobLayout, element));
#endif
    int r = 0;
    if (element->type != -1)
        r = g_RenderTaskDrawers[element->type & 0xFFFF](mobLayout, element);
    if (!r) {
        Vec4A v;
        Mat4A matrix;
        TexColorVertex verts[4];
        memcpy(&matrix, &element->matrix, 0x40);
        if (element->flags & RENDER_TASK_USES_CAMERA) {
            Vec2W a, b, d, q;
            d.x = matrix.m[12] - ((LayoutCamera *)g_LayoutCamera)->pos.x;
            d.y = matrix.m[13] - ((LayoutCamera *)g_LayoutCamera)->pos.y;
            b = d;
            a = b;
            matrix.m[12] = a.x;
            matrix.m[13] = a.y;
            if (((LayoutCamera *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&matrix, (Mat4A *)&g_LayoutCameraMatrix, &matrix);
            element->position[0].base = matrix.m[12];
            element->position[1].base = matrix.m[13];
            element->position[2].base = matrix.m[14];
        }
        if (element->color.current.a && !(element->flags & RENDER_TASK_NO_IMAGE)) {
            TexRef *texRef = TexBank_GetImage(element->frame);
            if (texRef) {
                int i;
                v.x = -(float)texRef->halfWidth;
                v.y = -(float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[0].x = v.x;
                verts[0].y = v.y;
                verts[0].z = v.z;
                v.x = (float)texRef->halfWidth;
                v.y = -(float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[1].x = v.x;
                verts[1].y = v.y;
                verts[1].z = v.z;
                v.x = -(float)texRef->halfWidth;
                v.y = (float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[2].x = v.x;
                verts[2].y = v.y;
                verts[2].z = v.z;
                v.x = (float)texRef->halfWidth;
                v.y = (float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[3].x = v.x;
                verts[3].y = v.y;
                verts[3].z = v.z;
                for (i = 0; i < 4; i++)
                    verts[i].color = element->color.current.word;
                verts[0].u = 0.0f;
                verts[0].v = 0.0f;
                verts[1].u = texRef->width;
                verts[1].v = 0.0f;
                verts[2].u = 0.0f;
                verts[2].v = texRef->height;
                verts[3].u = texRef->width;
                verts[3].v = texRef->height;
                if (texRef->texture && (texRef->texture->image->flags & TEX_IMAGE_TILED))
                    Gfx_DrawTiledImage(0.0f, 0.0f, verts, element->blend, element->flip, element->frame,
                        mobLayout->layer, element->priority);
                else
                    Gfx_DrawPoly(verts, 0.0f, 0.0f, element->blend, element->flip, element->frame, mobLayout->layer,
                        element->priority);
            }
        }
    }
}

typedef struct CircleTaskData {
    float radius;
    int segments;
} CircleTaskData;

int RenderTask_DrawCircle(MobLayout *mobLayout, RenderTask *task)
{
    CircleTaskData *data = (CircleTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        Gfx_DrawCircle(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius,
            data->segments, task->color.current.word, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}

typedef struct CircleGradientTaskData {
    float radius;
    int segments;
    LayoutColor centerColor;
    LayoutColor edgeColor;
} CircleGradientTaskData;

extern "C" {
int RenderTask_DrawCircleGradient(MobLayout *mobLayout, RenderTask *task)
{
    CircleGradientTaskData *data = (CircleGradientTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        LayoutColor k0, k1;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        k0.word = data->centerColor.word;
        k1.word = data->edgeColor.word;
        k0.a = data->centerColor.a * (float)task->color.current.a / 255.0f;
        k1.a = data->edgeColor.a * (float)task->color.current.a / 255.0f;
        Gfx_DrawCircleGradient(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius,
            data->segments, k0.word, k1.word, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}
}

typedef struct RingTaskData {
    float radius;
    float radius2;
    int segments;
} RingTaskData;

int RenderTask_DrawRing(MobLayout *mobLayout, RenderTask *task)
{
    RingTaskData *data = (RingTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        Gfx_DrawRing(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius, data->radius2,
            data->segments, task->color.current.word, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}

typedef struct RingGradientTaskData {
    float radius;
    float radius2;
    int segments;
    LayoutColor color1;
    LayoutColor color2;
} RingGradientTaskData;

extern "C" {
int RenderTask_DrawRingGradient(MobLayout *mobLayout, RenderTask *task)
{
    RingGradientTaskData *data = (RingGradientTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        LayoutColor k0, k1;
        Mat4A matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, task);
        k0.word = data->color1.word;
        k1.word = data->color2.word;
        k0.a = data->color1.a * (float)task->color.current.a / 255.0f;
        k1.a = data->color2.a * (float)task->color.current.a / 255.0f;
        Gfx_DrawRingGradient(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius,
            data->radius2, data->segments, k0.word, k1.word, task->blend, task->frame, mobLayout->layer,
            task->priority);
    }
    return r;
}
}

int RenderTask_DrawPortrait(void *a0, RenderTask *renderTask)
{
    if (renderTask->frame != -1) {
        MobLayout *res = (MobLayout *)LayoutRes_Get(0x20, 1);
        RenderTask *part = &((RenderTask *)res->parts)[(Addr)renderTask->param];
        if (part->color.current.a) {
            int hi = renderTask->frame >> 16;
            int lo = renderTask->frame & 0xFFFF;
            int bg = hi;
            switch (hi) {
            case 0x87:
                bg = 0x5A;
                break;
            case 0x88:
                bg = 0x5B;
                break;
            case 0x89:
                bg = 0x5C;
                break;
            case 0x8A:
                bg = 0x7F;
                break;
            case 0x8B:
                bg = 0x50;
                break;
            case 0x8C:
                bg = 0x51;
                break;
            case 0x8D:
                bg = 0x82;
                break;
            case 0x8E:
                bg = 0x69;
                break;
            case 0x8F:
                bg = 0x52;
                break;
            case 0x90:
                bg = 0x81;
                break;
            case 0x91:
                bg = 0x7C;
                break;
            case 0x92:
                bg = 0x72;
                break;
            case 0x93:
                bg = 0x7B;
                break;
            }
            TexRef *texRef = TexBank_GetImage(bg << 16);
            if (texRef) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, bg << 16, 0, part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, bg << 16, g_NamePlateLayer, part->priority + 5);
            }
            texRef = TexBank_GetImage((hi << 16) | lo);
            if (texRef) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, (hi << 16) | lo, 0, part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, (hi << 16) | lo, g_NamePlateLayer, part->priority + 5);
            }
        }
    }
    return 1;
}

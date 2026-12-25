#include "game/render_task.h"
#include "game/dialog_box_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_task_funcs.h"
#include "game/name_plate_globals.h"
#include "game/rect.h"
#include "game/render_task_funcs.h"
#include "game/script_state.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_task_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Gfx_DrawTiledImage(TexColorVertex *, int, int, int, int, int, float, float);
void Gfx_DrawPoly(TexColorVertex *, int, int, int, int, int, float, float);
extern void RenderTask_ApplyCamera(Mat4A *m, RenderTask *b);
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);
void Text_DrawTwoColor(float, float, float, float, int, int, const char *, int, unsigned int, unsigned int, int,
    unsigned int, int, int, int, int);
void Gfx_DrawCircle(float, float, float, float, float, int, int, int, int, int, int);
int Gfx_DrawCircleGradient(float, float, float, float, float, int, int, int, int, int, int, int);
void Gfx_DrawRing(float, float, float, float, float, float, int, int, int, int, int, int);
int Gfx_DrawRingGradient(float, float, float, float, float, float, int, int, int, int, int, int, int);
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);
}

void RenderTask_Clear(void *renderTask)
{
    int i;
    void *var_a1;
    void *var_a2;
    void *var_a3;

    (*(int *)((char *)renderTask + 0)) = 0;
    (*(int *)((char *)renderTask + 4)) = -1;
    (*(int *)((char *)renderTask + 8)) = 0;
    (*(int *)((char *)renderTask + 0x184)) = -1;
    (*(int *)((char *)renderTask + 0x190)) = 0;
    (*(int *)((char *)renderTask + 0x14)) = -1;
    (*(int *)((char *)renderTask + 0x18)) = 0;
    (*(int *)((char *)renderTask + 0x20)) = -1;
    (*(int *)((char *)renderTask + 0x10)) = 0;
    (*(int *)((char *)renderTask + 0x24)) = 0;
    (*(int *)((char *)renderTask + 0x28)) = 0;
    (*(int *)((char *)renderTask + 0x2C)) = 0;
    (*(int *)((char *)renderTask + 0x30)) = 0;
    (*(int *)((char *)renderTask + 0x1C)) = 0;
    (*(int *)((char *)renderTask + 0xC)) = 0;
    i = 0;
    var_a3 = renderTask;
    var_a2 = renderTask;
    var_a1 = renderTask;
    do {
        (*(int *)((char *)var_a3 + 0x48)) = 0;
        (*(float *)((char *)var_a3 + 0x34)) = 0.0f;
        (*(float *)((char *)var_a3 + 0x38)) = 0.0f;
        (*(int *)((char *)var_a2 + 0xA4)) = 0;
        (*(float *)((char *)var_a2 + 0x94)) = 100.0f;
        (*(float *)((char *)var_a2 + 0x98)) = 100.0f;
        (*(int *)((char *)var_a2 + 0xF8)) = 0;
        (*(float *)((char *)var_a2 + 0xE8)) = 0.0f;
        (*(float *)((char *)var_a2 + 0xEC)) = 0.0f;
        (*(int *)((char *)var_a1 + 0x150)) = 0;
        i += 1;
        var_a3 = (void *)((signed char *)var_a3 + 0x20);
        var_a2 = (void *)((signed char *)var_a2 + 0x1C);
        var_a1 = (void *)((signed char *)var_a1 + 0x18);
    } while (i < 3);
    Vfpu_Mat4Identity(((void *)((signed char *)renderTask + 0x1A0)));
}

void RenderTask_AnimatePos(Script *script, int partIndex, int axis, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].from =
        ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].current;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].flags &= ~0x3F;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].position[axis].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= 1;
}

void RenderTask_AnimateScale(Script *script, int partIndex, int axis, int from, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].from = from;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].flags &= ~0x7;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].scale[axis].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= 1;
}

void RenderTask_AnimateRot(Script *script, int partIndex, int axis, int to, int duration, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].from =
        ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].current;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].to = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].duration = duration;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].flags &= ~0xF;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].rotation[axis].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= 1;
}

void RenderTask_StartWave(
    Script *script, int partIndex, int axis, int amplitude, int damping, int speed, int angle, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].amplitude = amplitude;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].damping = damping / 100.0f;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].speed = speed;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].angle = angle;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].flags &= ~0x7;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].wave[axis].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[partIndex].flags |= 1;
}

void RenderTask_DrawAll(int mobLayout)
{
    unsigned int *puVar1;
    int iVar2;
    int i;

    i = 0;
    if (i < *(int *)(mobLayout + 0x84)) {
        iVar2 = 0;
        do {
            puVar1 = (unsigned int *)(*(int *)(mobLayout + 0x88) + iVar2);
            if ((*puVar1 & 1) != 0) {
                RenderTask_Draw((MobLayout *)mobLayout, (Elem *)puVar1);
            }
            i = i + 1;
            iVar2 = iVar2 + 0x1e0;
        } while (i < *(int *)(mobLayout + 0x84));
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
    if ((renderTask->type & 0xFFFF) == 8) {
        renderTask->flags &= ~0x100;
        if (!Layout_GetPartOffset(mobLayout, i, renderTask, pos, scale, rot))
            return;
        renderTask->flags |= 0x100;
    }
    for (k = 0; k < 3; k++) {
        TaskWave *wave = &renderTask->wave[k];
        int flags = wave->flags;
        for (int j = 0; j < 3; j++, flags >>= 1) {
            if (!(flags & 1))
                continue;
            switch (j) {
            case 0:
                pos[k] += wave->current;
                break;
            case 1:
                scale[k] += wave->current / 100.0f;
                break;
            case 2:
                rot[k] += wave->current;
                break;
            }
        }
    }
    if (renderTask->rotation[1].flags & 0x80000000)
        sceVfpuMatrix4RotY(&matrix, &matrix, rot[1] * 0.017453292f);
    if (renderTask->rotation[0].flags & 0x80000000)
        sceVfpuMatrix4RotX(&matrix, &matrix, rot[0] * 0.017453292f);
    if (renderTask->rotation[2].flags & 0x80000000)
        sceVfpuMatrix4RotZ(&matrix, &matrix, rot[2] * 0.017453292f);
    if ((renderTask->scale[0].flags | renderTask->scale[1].flags | renderTask->scale[2].flags) & 0x80000000) {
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
    } else if ((mobLayout->flags & 4) && !(renderTask->flags & 0x40)) {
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

typedef struct __attribute__((aligned(16))) Mat {
    float m[12];
    Vec2W t;
} Mat;

typedef struct FMat {
    float m[12];
    float x, y, z, w;
} FMat;

typedef struct Sub {
    char p0[0x14];
    int flags;
} Sub;

typedef struct Tex {
    char p0[8];
    Sub *sub;
} Tex;

typedef struct Cam {
    float zoom;
    char p4[0xC];
    float x, y;
} Cam;

typedef struct Elem {
    int flags;
    int icon;
    int blend, flip, priority;
    char p14[0xC];
    int cb;
    char p24[0x14];
    float x;
    char p3C[0x1C];
    float y;
    char p5C[0x1C];
    float z;
    char p7C[0x108];

    union {
        int color;
        unsigned char c[4];
    } u;

    char p188[0x18];
    float mat[16];
} Elem;

extern "C" {
extern int (*D_08A2A178[1])(MobLayout *, Elem *);
}

void RenderTask_Draw(MobLayout *mobLayout, Elem *element)
{
    int r = 0;
    if (element->cb != -1)
        r = D_08A2A178[element->cb & 0xFFFF](mobLayout, element);
    if (!r) {
        Vec4A v;
        Mat matrix;
        TexColorVertex verts[4];
        memcpy(&matrix, element->mat, 0x40);
        if (element->flags & 0x20) {
            Vec2W a, b, d, q;
            d.x = matrix.t.x - ((Cam *)g_LayoutCamera)->x;
            d.y = matrix.t.y - ((Cam *)g_LayoutCamera)->y;
            b = d;
            a = b;
            matrix.t.x = a.x;
            matrix.t.y = a.y;
            if (((Cam *)g_LayoutCamera)->zoom != 1.0f)
                Vfpu_Mat4Mul(&matrix, ((Mat *)&g_LayoutCameraMatrix), &matrix);
            element->x = matrix.t.x;
            element->y = matrix.t.y;
            element->z = ((FMat *)&matrix)->z;
        }
        if (element->u.c[3] && !(element->flags & 4)) {
            TexRef *texRef = TexBank_GetImage(element->icon);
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
                    verts[i].color = element->u.color;
                verts[0].u = 0.0f;
                verts[0].v = 0.0f;
                verts[1].u = texRef->width;
                verts[1].v = 0.0f;
                verts[2].u = 0.0f;
                verts[2].v = texRef->height;
                verts[3].u = texRef->width;
                verts[3].v = texRef->height;
                if (((Tex *)texRef->texture) && (((Tex *)texRef->texture)->sub->flags & 1))
                    Gfx_DrawTiledImage(verts, element->blend, element->flip, element->icon, mobLayout->layer,
                        element->priority, 0.0f, 0.0f);
                else
                    Gfx_DrawPoly(verts, element->blend, element->flip, element->icon, mobLayout->layer,
                        element->priority, 0.0f, 0.0f);
            }
        }
    }
}

struct ColorTrack {
    LayoutColor cur, from, to;
    int flags, time, dur;
};

#define LERPC(k, A, B) c->cur.k = c->A.k + (c->B.k - c->A.k) / (float)total * c->time;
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
        e->flags |= 2;                                                                                                 \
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
        e->flags |= 2;                                                                                                 \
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
        e->flags |= 2;                                                                                                 \
    }

static inline float Wrap(float a)
{
    return a > 180.0f ? a - 360.0f : a < -180.0f ? a + 360.0f : a;
}

static inline float Fix(int step)
{
    return (float)step / 256.0f;
}

void RenderTask_UpdateAll(MobLayout *o)
{
    for (int i = 0; i < o->count; i++) {
        RenderTask *e = &((RenderTask *)o->parts)[i];
        if (!(e->flags & 1))
            continue;
        int j, k, bits;
        ColorTrack *c = ((ColorTrack *)&e->color);
        bits = c->flags;
        for (j = 0; j < 4; j++) {
            if (bits & 1)
                switch (j) {
                case 0:
                case 3: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(from, to)
                    } else if (j == 3) {
                        RenderTask_Clear(e);
                        continue;
                    } else {
                        c->cur.word = c->to.word;
                        c->flags &= ~1;
                    }
                    break;
                }
                case 1: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(from, to)
                    } else {
                        c->time = 0;
                        c->cur.word = c->to.word;
                        c->flags &= ~2;
                        c->flags |= 4;
                    }
                    break;
                }
                case 2: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(to, from)
                    } else {
                        c->time = 0;
                        c->cur.word = c->from.word;
                        c->flags &= ~4;
                        c->flags |= 2;
                    }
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
                    switch (j) {
                    case 0:
                        LINEAR(track, 1) break;
                    case 1:
                        EASEIN(track, 2) break;
                    case 2:
                        EASEOUT(track, 4) break;
                    case 3:
                        track->current += track->offset * Fix(o->speed);
                        if (track->current <= track->from)
                            track->current += track->to - track->from;
                        if (track->current > track->to)
                            track->current += track->from - track->to;
                        e->flags |= 2;
                        break;
                    case 5:
                        track->current += track->offset * Fix(o->speed);
                        e->flags |= 2;
                        break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *track = &e->scale[k];
            bits = track->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                        LINEAR(track, 1) break;
                    case 1:
                        EASEIN(track, 2) break;
                    case 2:
                        EASEOUT(track, 4) break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *track = &e->rotation[k];
            bits = track->flags;
            for (j = 0; j < 4; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                        track->current += track->from * Fix(o->speed);
                        track->current = Wrap(track->current);
                        e->flags |= 2;
                        break;
                    case 1:
                        LINEAR(track, 2) break;
                    case 2:
                        EASEIN(track, 4) break;
                    case 3:
                        EASEOUT(track, 8) break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskWave *wave = &e->wave[k];
            bits = wave->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                    case 1:
                    case 2: {
                        float dt = (float)o->speed / 256.0f;
                        wave->current = wave->amplitude * sinf(wave->angle * 0.017453292f);
                        wave->angle += wave->speed * dt;
                        wave->amplitude -= dt * (wave->amplitude - wave->amplitude * wave->damping);
                        e->flags |= 2;
                        break;
                    }
                    }
                bits >>= 1;
            }
        }
        switch (e->type & 0xFFFF) {
        case 9:
        case 0x1B:
            TextTask_Update(o, e);
            break;
        case 8:
            e->flags |= 2;
            break;
        }
        if (e->parent != -1)
            e->flags |= 2;
        if (e->flags & 2) {
            RenderTask_BuildMatrix(o, i, e, 0);
            e->flags &= ~2;
        }
        switch (e->type & 0xFFFF) {
        case 10:
        case 18:
        case 21:
        case 29:
            MobTask_Update(o, (MobPart *)e);
            break;
        }
    }
}

typedef struct B {
    char p0[8];
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    const char *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4 matrix;
} B;

int RenderTask_DrawText(MobLayout *mobLayout, void *task)
{
    int r = 1;
    if (((B *)task)->color.b.on) {
        Mat4 matrix;
        memcpy(&matrix, &((B *)task)->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, (RenderTask *)((B *)task));
        Text_Draw(matrix.m[12], matrix.m[13], ((B *)task)->baseScaleX, ((B *)task)->baseScaleY, -1, -1,
            ((B *)task)->data, 0, ((B *)task)->color.i, ((B *)task)->blend, 0x200000, mobLayout->layer,
            ((B *)task)->priority, 0, 0);
    }
    return r;
}

typedef union C {
    unsigned int u;

    struct {
        char p[3];
        unsigned char a;
    } b;
} C;

typedef struct DrawText2ColorB {
    char p0[8];
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    const char *data;
    char p20[4];
    C c24;
    C c28;
    char p2C[0x6C];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];
    C color;
    char p188[0x18];
    Mat4A matrix;
} DrawText2ColorB;

int RenderTask_DrawText2Color(MobLayout *mobLayout, void *task)
{
    int r = 1;
    if (((DrawText2ColorB *)task)->color.b.a) {
        C c1, c2;
        Mat4A matrix;
        memcpy(&matrix, &((DrawText2ColorB *)task)->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, (RenderTask *)((DrawText2ColorB *)task));
        c1.u = ((DrawText2ColorB *)task)->c24.u;
        c2.u = ((DrawText2ColorB *)task)->c28.u;
        c1.b.a = ((DrawText2ColorB *)task)->color.b.a;
        c2.b.a = ((DrawText2ColorB *)task)->color.b.a;
        Text_DrawTwoColor(matrix.m[12], matrix.m[13], ((DrawText2ColorB *)task)->baseScaleX,
            ((DrawText2ColorB *)task)->baseScaleY, -1, -1, ((DrawText2ColorB *)task)->data, 0, c1.u, c2.u,
            ((DrawText2ColorB *)task)->blend, 0x200000, mobLayout->layer, ((DrawText2ColorB *)task)->priority, 0, 0);
    }
    return r;
}

typedef struct DrawCircleC {
    float radius;
    int segments;
} DrawCircleC;

typedef struct DrawCircleB {
    char p0[4];
    int frame;
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    DrawCircleC *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4 matrix;
} DrawCircleB;

int RenderTask_DrawCircle(MobLayout *mobLayout, void *task)
{
    DrawCircleC *data = ((DrawCircleB *)task)->data;
    int r = 1;
    if (((DrawCircleB *)task)->color.b.on) {
        Mat4 matrix;
        memcpy(&matrix, &((DrawCircleB *)task)->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, (RenderTask *)((DrawCircleB *)task));
        Gfx_DrawCircle(matrix.m[12], matrix.m[13], ((DrawCircleB *)task)->baseScaleX, ((DrawCircleB *)task)->baseScaleY,
            data->radius, data->segments, ((DrawCircleB *)task)->color.i, ((DrawCircleB *)task)->blend,
            ((DrawCircleB *)task)->frame, mobLayout->layer, ((DrawCircleB *)task)->priority);
    }
    return r;
}

typedef union K {
    int i;

    struct {
        unsigned char r, g, b, a;
    } c;
} K;

typedef struct DrawCircleGradientC {
    float radius;
    int segments;
    K centerColor;
    K edgeColor;
} DrawCircleGradientC;

typedef struct DrawCircleGradientB {
    char p0[4];
    int frame;
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    DrawCircleGradientC *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4 matrix;
} DrawCircleGradientB;

extern "C" {
int RenderTask_DrawCircleGradient(MobLayout *mobLayout, DrawCircleGradientB *task)
{
    DrawCircleGradientC *data = task->data;
    int r = 1;
    if (task->color.b.on) {
        Mat4 matrix;
        K k0, k1;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, (RenderTask *)task);
        k0.i = data->centerColor.i;
        k1.i = data->edgeColor.i;
        k0.c.a = data->centerColor.c.a * (float)task->color.b.on / 255.0f;
        k1.c.a = data->edgeColor.c.a * (float)task->color.b.on / 255.0f;
        Gfx_DrawCircleGradient(matrix.m[12], matrix.m[13], task->baseScaleX, task->baseScaleY, data->radius,
            data->segments, k0.i, k1.i, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}
}

typedef struct DrawRingC {
    float radius;
    float radius2;
    int segments;
} DrawRingC;

typedef struct DrawRingB {
    char p0[4];
    int frame;
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    DrawRingC *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4 matrix;
} DrawRingB;

int RenderTask_DrawRing(MobLayout *mobLayout, void *task)
{
    DrawRingC *data = ((DrawRingB *)task)->data;
    int r = 1;
    if (((DrawRingB *)task)->color.b.on) {
        Mat4 matrix;
        memcpy(&matrix, &((DrawRingB *)task)->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, (RenderTask *)((DrawRingB *)task));
        Gfx_DrawRing(matrix.m[12], matrix.m[13], ((DrawRingB *)task)->baseScaleX, ((DrawRingB *)task)->baseScaleY,
            data->radius, data->radius2, data->segments, ((DrawRingB *)task)->color.i, ((DrawRingB *)task)->blend,
            ((DrawRingB *)task)->frame, mobLayout->layer, ((DrawRingB *)task)->priority);
    }
    return r;
}

typedef struct DrawRingGradientC {
    float radius;
    float radius2;
    int segments;
    K color1;
    K color2;
} DrawRingGradientC;

typedef struct DrawRingGradientB {
    char p0[4];
    int frame;
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    DrawRingGradientC *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4A matrix;
} DrawRingGradientB;

extern "C" {
int RenderTask_DrawRingGradient(MobLayout *mobLayout, DrawRingGradientB *task)
{
    DrawRingGradientC *data = task->data;
    int r = 1;
    if (task->color.b.on) {
        K k0, k1;
        Mat4A matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, (RenderTask *)task);
        k0.i = data->color1.i;
        k1.i = data->color2.i;
        k0.c.a = data->color1.c.a * (float)task->color.b.on / 255.0f;
        k1.c.a = data->color2.c.a * (float)task->color.b.on / 255.0f;
        Gfx_DrawRingGradient(matrix.m[12], matrix.m[13], task->baseScaleX, task->baseScaleY, data->radius,
            data->radius2, data->segments, k0.i, k1.i, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}
}

typedef struct Item {
    char pad0[0x10];
    int priority;
    char pad14[0x1C - 0x14];
    Rect *rect;
    char pad20[0x38 - 0x20];
    float baseX;
    char pad3C[0x58 - 0x3C];
    float baseY;
} Item;

int RenderTask_SetScissor(MobLayout *mobLayout, Item *item)
{
    Rect rect;
    Rect *src = item->rect;
    rect.x = src->x;
    rect.y = src->y;
    rect.w = src->w;
    rect.h = src->h;
    float x = item->baseX;
    float y = item->baseY;
    GfxCmd_PushScissor(&rect, mobLayout->layer, item->priority, x, y);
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
    data = ((int)renderTask->data);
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

struct Entry88 {
    char pad0[0xC];
    int flip;
    int priority;
    char pad14[0x170];

    union {
        int color;

        struct {
            unsigned char r, g, b, a;
        } c;
    } u;

    char pad188[0x48];
    float matrixX;
    float matrixY;
    char pad1D8[8];
};

int RenderTask_DrawPortrait(void *a0, RenderTask *renderTask)
{
    if (renderTask->frame != -1) {
        MobLayout *res = (MobLayout *)LayoutRes_Get(0x20, 1);
        Entry88 *part = &((Entry88 *)res->parts)[((int)renderTask->param)];
        if (part->u.c.a) {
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
                    Gfx_DrawSprite(part->matrixX + (float)texRef->halfWidth, part->matrixY + (float)texRef->halfHeight,
                        1.0f, 1.0f, 0.0f, part->u.color, renderTask->blend, part->flip, bg << 16, 0,
                        part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrixX + (float)texRef->halfWidth, part->matrixY + (float)texRef->halfHeight,
                        1.0f, 1.0f, 0.0f, part->u.color, renderTask->blend, part->flip, bg << 16, g_NamePlateLayer,
                        part->priority + 5);
            }
            texRef = TexBank_GetImage((hi << 16) | lo);
            if (texRef) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(part->matrixX + (float)texRef->halfWidth, part->matrixY + (float)texRef->halfHeight,
                        1.0f, 1.0f, 0.0f, part->u.color, renderTask->blend, part->flip, (hi << 16) | lo, 0,
                        part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrixX + (float)texRef->halfWidth, part->matrixY + (float)texRef->halfHeight,
                        1.0f, 1.0f, 0.0f, part->u.color, renderTask->blend, part->flip, (hi << 16) | lo,
                        g_NamePlateLayer, part->priority + 5);
            }
        }
    }
    return 1;
}

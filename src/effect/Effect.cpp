#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_ref_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/mat4_funcs.h"
#include "game/psp_funcs.h"
#include "game/script_context_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
unsigned char func_089560A4(int);
extern int EffectLists_Delete();
}

unsigned int Effect_NeedsUnitMatrix(int param_1, int param_2)
{
    if ((param_1 == 0x31f9000) && (param_2 == 0x17)) {
        return 1;
    }
    if ((param_1 == 0x325d000) && (param_2 == 0x17)) {
        return 1;
    }
    return 0;
}

struct Mtx4 {
    int m[16];
};

void Effect_ApplySpawnParams(Effect *a0)
{
    Vec3WA z;
    MatrixRows m;
    if (g_ScriptContext.effectFlags & 1) {
        a0->position = *(Vec3 *)&g_ScriptContext.effectPosition;
        a0->rotation = *(Vec3 *)&g_ScriptContext.effectRotation;
        g_ScriptContext.effectPosition = *(Vec3WA *)&z;
        g_ScriptContext.effectRotation = *(Vec3WA *)&z;
        g_ScriptContext.effectFlags &= ~1;
    } else if (g_ScriptContext.effectFlags & 2) {
        Effect_SetMatrix(a0, &g_ScriptContext.effectMatrix);
        g_ScriptContext.effectMatrix = *(MatrixRows *)&m;
        g_ScriptContext.effectFlags &= ~2;
    }
    if (g_ScriptContext.effectFlags & 8) {
        a0->key2 = g_ScriptContext.effectKey;
        g_ScriptContext.effectKey = -1;
        g_ScriptContext.effectFlags &= ~8;
    }
    if (g_ScriptContext.effectFlags & 0x20) {
        a0->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~0x20;
    }
    if (g_ScriptContext.effectFlags & 4) {
        if (g_ScriptContext.effectOptions & 1) {
            a0->flags |= 0x4000;
        }
        g_ScriptContext.effectOptions = 0;
        g_ScriptContext.effectFlags &= ~4;
    }
}

Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *v)
{
    Effect *effect = (Effect *)EffectSystem_CreateWithCallback(kind, 1, (unsigned char *)FieldEffect_Add);
    if (effect) {
        Effect_ApplySpawnParams(effect);
        if (v->x != 0.0f || v->y != 0.0f) {
            switch (mode) {
            case 0:
                effect->updateCallback = FieldEffect_FadeByRange;
                effect->updateArg = v;
                break;
            case 1:
                effect->updateCallback = FieldEffect_FadeByRangeOnce;
                effect->updateArg = v;
                break;
            }
        }
    }
    return effect;
}

void Effect_UpdateFlags(Effect *a0)
{
    if (!(a0->flags & 0x20)) {
        unsigned short v;
        v = ((-0.00001f < a0->position.x < 0.00001f) && (-0.00001f < a0->position.y < 0.00001f) &&
                (-0.00001f < a0->position.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~1) | v;
        v = ((-0.00001f < a0->rotation.x < 0.00001f) && (-0.00001f < a0->rotation.y < 0.00001f) &&
                (-0.00001f < a0->rotation.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~2) | (v << 1);
        v = ((-0.00001f < a0->scale.x < 0.00001f) && (-0.00001f < a0->scale.y < 0.00001f) &&
                (-0.00001f < a0->scale.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~4) | (v << 2);
    }
    {
        unsigned short v =
            (a0->color.x == 1.0f && a0->color.y == 1.0f && a0->color.z == 1.0f && a0->color.w == 1.0f) ? 0 : 1;
        v &= 1;
        a0->flags = (a0->flags & ~0x10) | (v << 4);
    }
}

void Effect_UpdateMatrix(Effect *effect)
{
    Mat4 rot, scale, m, unused;
    Vec4 v;
    if (effect->flags & 0x20)
        return;
    if (effect->flags & 0x40)
        return;
    if ((effect->flags & 1) || (effect->flags & 2) || (effect->flags & 4)) {
        Vfpu_Mat4Identity(&rot);
        Vfpu_Mat4Identity(&scale);
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&unused);
        Mat4_ScaleRow0(&rot, &rot, effect->scale.x);
        Mat4_ScaleRow1(&rot, &rot, effect->scale.y);
        Mat4_ScaleRow2(&rot, &rot, effect->scale.z);
        Mat4_RotateYXZ(&scale, &scale, effect->rotation.x, effect->rotation.y, effect->rotation.z);
        Vfpu_Mat4Mul(&m, &rot, &scale);
        v.x = effect->position.x;
        v.y = effect->position.y;
        v.z = effect->position.z;
        v.w = 0.0f;
        Vfpu_Mat4Translate(&effect->world, &m, &v);
        Vfpu_Mat4Translate(&effect->local, &scale, &v);
    } else {
        Vfpu_Mat4Identity(&effect->world);
        Vfpu_Mat4Identity(&effect->local);
    }
}

typedef struct S_func_08954330_p0 {
    char pad0[0xC];
    float time;
    unsigned char field_0x10;
    char pad11[0x3F];
    unsigned char field_0x50;
    char pad51[0x3F];
    unsigned short flags;
    char pad92[0x4A];
    int updateCallback;
    int drawCallback;
    int updateArg;
    int drawArg;
    char padEC[0xC];
    int skeleton;
    int fFC;
    int f100;
    float timeScale;
    unsigned char field_0x108;
    char pad109[0xB];
    unsigned char field_0x114;
    char pad115[0xB];
    unsigned char field_0x120;
    char pad121[0xF];
    float colorR;
    float colorG;
    float colorB;
    float colorA;
    unsigned char f140;
    char pad141[0x23];
    int key2;
} S_func_08954330_p0;

void Effect_ResetTransform(Effect *effect)
{
    S_func_08954330_p0 *p0 = (S_func_08954330_p0 *)effect;
    p0->time = 0.0;
    p0->flags = 0;
    p0->skeleton = 0;
    p0->fFC = 0;
    p0->f100 = 0;
    p0->timeScale = 1.0;
    p0->key2 = -1;
    Vfpu_Mat4Identity(&p0->field_0x10);
    Vfpu_Mat4Identity(&p0->field_0x50);
    Vfpu_Vec3Set(&p0->field_0x108, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&p0->field_0x114, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&p0->field_0x120, 1.0, 1.0, 1.0);
    p0->colorA = 1.0;
    p0->colorB = 1.0;
    p0->colorG = 1.0;
    p0->colorR = 1.0;
    p0->f140 = '\0';
    p0->updateCallback = 0;
    p0->drawCallback = 0;
    p0->updateArg = 0;
    p0->drawArg = 0;
}

int Effect_ClearTracks(Effect *p0)
{
    int r0 = (int)sceVfpuMemset((unsigned char *)((char *)p0 + 146), -1, 0x40);
    p0->trackCount = 0;
    p0->lights = 0;
    return r0;
}

void Effect_FreeTracks(Effect *effect)
{
    int temp_a0;
    int var_s2;
    void *var_s1;

    var_s2 = 0;
    var_s1 = effect;
    do {
        EffectTrackPool_Free((*(short *)((char *)var_s1 + 0x92)));
        var_s2 += 1;
        var_s1 = (void *)((signed char *)var_s1 + 2);
    } while (var_s2 < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)effect + 0x92), -1, 0x40);
    temp_a0 = (*(int *)((char *)effect + 0xD8));
    (*(signed char *)((char *)effect + 0xD2)) = 0;
    if (temp_a0 != 0) {
        EffectHeap_Free((void *)temp_a0);
        (*(int *)((char *)effect + 0xD8)) = 0;
    }
}

int Effect_Init(Effect *p0)
{
    EffectRef_Clear(p0);
    Effect_ResetTransform(p0);
    Effect_ClearTracks(p0);
    int r3 = EffectHandle_New();
    p0->skeleton = r3;
    int r4 = EffectHandle_New();
    p0->fFC = r4;
    int r5 = EffectHandle_New();
    p0->f100 = r5;
    return r5;
}

void Effect_Release(Effect *effect)
{
    unsigned short temp_a0;
    void *temp_s1;

    EffectHandle_Free((*(int *)((char *)effect + 0x100)));
    (*(int *)((char *)effect + 0x100)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xFC)));
    (*(int *)((char *)effect + 0xFC)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xF8)));
    (*(int *)((char *)effect + 0xF8)) = 0;
    if ((*(int *)((char *)effect + 0)) != 0) {
        temp_s1 = (*(void **)((char *)effect + 8));
        if ((int)(*(unsigned char *)((char *)effect + 0xD2)) > 0) {
            Effect_FreeTracks(effect);
        }
        temp_a0 = (*(unsigned short *)((char *)temp_s1 + 0x1C));
        if ((int)temp_a0 > 0) {
            (*(unsigned short *)((char *)temp_s1 + 0x1C)) = (unsigned short)(temp_a0 - 1);
        }
        EffectPack_ReleaseIfUnused((EffectPack *)temp_s1);
        EffectRef_Clear(effect);
    }
}

typedef struct F {
    unsigned short lo : 7, f7 : 1, f8 : 1, f9 : 1, f10 : 1, f11 : 1, hi : 4;
} F;

typedef struct O {
    int a;
    int b;
    int c;
    float t;
    char pad[0x90 - 0x10];

    union {
        short all;
        F f;
    } u;

    char pad2[0xD4 - 0x92];
    int d4;
} O;

int Effect_Setup(Effect *effect, int a, int b, int c, int d)
{
    O *o = (O *)effect;
    if (a == 0 || b == 0)
        return 0;
    o->a = a;
    o->t = 0.0f;
    o->b = b;
    o->c = c;
    o->d4 = 0;
    o->u.all = 0;
    o->u.f.f7 = func_089560A4(b);
    o->u.f.f8 = (unsigned short)d;
    o->u.f.f11 = 0;
    o->u.f.f10 = 1;
    Effect_CreateTracks((Effect *)o);
    return 1;
}

void Effect_Update(Effect *effect, float dt)
{
    if (effect->updateCallback && !(effect->callbackFlags & 1)) {
        if (!(*(int (**)(Effect *, void *))&effect->updateCallback)(effect, effect->updateArg))
            return;
    }
    if (effect->trackCount && !(effect->flags & 0x2000)) {
        int active = 0;
        int i;
        dt = effect->timeScale * dt;
        Effect_UpdateFlags(effect);
        Effect_UpdateMatrix(effect);
        if (effect->lights) {
            ((char *)effect->lights)[0xEC] = 0;
        }
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(effect);
        for (i = 0; i < 0x20; i++) {
            struct EffectTrack *track = (EffectTrack *)EffectTrackPool_Get(effect->trackIds[i]);
            if (track) {
                if (effect->flags & 0x200) {
                    track->flags |= 4;
                }
                if (EffectTrack_Update((EffectTrackView *)track, (unsigned int)effect->time, (int)effect->data, dt)) {
                    active++;
                }
            }
        }
        if (!active) {
            if (effect->flags & 0x100) {
                Effect_Delete(effect);
                return;
            }
            Effect_FreeTracks(effect);
        }
        effect->time += dt;
    }
    if (effect->updateCallback && (effect->callbackFlags & 1)) {
        (*(int (**)(Effect *, void *))&effect->updateCallback)(effect, effect->updateArg);
    }
}

void Effect_Draw(Effect *effect)
{
    int ok = 1;
    if (effect->drawCallback)
        ok = (*(int (**)(Effect *, int))&effect->drawCallback)(effect, effect->drawArg);
    if (ok && (effect->flags & 0x400) && effect->trackCount) {
        int i = 0;
        int st = (int)sceGuGetAllStatus();
        sceGuSetStatus(0, 1);
        sceGuAlphaFunc(7, 0, 0xFF);
        sceGuSetStatus(1, 1);
        sceGuSetStatus(2, 1);
        sceGuSetStatus(3, 0);
        sceGuSetStatus(4, 1);
        sceGuSetStatus(5, 0);
        sceGuSetStatus(6, 0);
        sceGuSetStatus(7, 0);
        sceGuSetStatus(9, 0);
        sceGuSetStatus(10, 0);
        sceGuSetStatus(11, 0);
        sceGuSetStatus(12, 0);
        sceGuSetStatus(13, 0);
        sceGuSetStatus(14, 0);
        sceGuSetStatus(21, 0);
        sceGuDepthMask(1);
        sceGuShadeModel(1);
        EffectRender_ResetState();
        Effect_UpdateFlags(effect);
        EffectContext_BeginDraw(effect);
        for (; i < effect->trackCount; i++) {
            void *m = (void *)EffectTrackPool_Get(effect->trackIds[i]);
            if (m)
                EffectTrack_Draw((EffectTrack *)m, effect);
        }
        sceGuSetAllStatus((void *)st);
    }
}

typedef struct Ent28 {
    Vec3 position;
    Vec3 color;
    float radiusSquared;
} Ent28;

typedef struct SubD8 {
    char pad0[0xC];
    Ent28 lights[8];
    unsigned char count;
} SubD8;

void Effect_AddLight(Effect *effect, Vec3 *a, Vec3 *b, float f)
{
    if (((SubD8 *)effect->lights)->count < 8) {
        Ent28 *e = &((SubD8 *)effect->lights)->lights[((SubD8 *)effect->lights)->count];
        e->position = *a;
        e->color = *b;
        e->radiusSquared = f;
        ((SubD8 *)effect->lights)->count++;
    }
}

void Effect_ClearTracksOf(EffectView *effectView)
{
    Effect_FreeTracks((Effect *)effectView);
}

void Effect_Delete(Effect *p0)
{
    if (!(p0 == 0)) {
        p0->updateCallback = 0;
        p0->drawCallback = 0;
        p0->updateArg = 0;
        p0->drawArg = 0;
        p0->bone = 0;
        p0->target = 0;
        p0->fF4 = 0;
        p0->callbackFlags = 0;
    }
    EffectLists_Delete();
}

void Effect_RequestEnd(Effect *effect)
{
    effect->tag = 1;
}

void Effect_SetMatrix(Effect *p0, void *p1)
{
    p0->flags = (p0->flags | 0x20);
    Vfpu_Mat4Copy((Mat44A *)((char *)p0 + 16), (const Mat44A *)p1);
    Vfpu_Mat4Copy((Mat44A *)((char *)p0 + 80), (const Mat44A *)p1);
}

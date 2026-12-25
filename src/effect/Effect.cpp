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

unsigned int Effect_NeedsUnitMatrix(int id, int kind)
{
    if ((id == 0x31f9000) && (kind == 0x17)) {
        return 1;
    }
    if ((id == 0x325d000) && (kind == 0x17)) {
        return 1;
    }
    return 0;
}

void Effect_ApplySpawnParams(Effect *effect)
{
    Vec3WA zero;
    MatrixRows matrix;
    if (g_ScriptContext.effectFlags & 1) {
        effect->position = *(Vec3 *)&g_ScriptContext.effectPosition;
        effect->rotation = *(Vec3 *)&g_ScriptContext.effectRotation;
        g_ScriptContext.effectPosition = *(Vec3WA *)&zero;
        g_ScriptContext.effectRotation = *(Vec3WA *)&zero;
        g_ScriptContext.effectFlags &= ~1;
    } else if (g_ScriptContext.effectFlags & 2) {
        Effect_SetMatrix(effect, &g_ScriptContext.effectMatrix);
        g_ScriptContext.effectMatrix = *(MatrixRows *)&matrix;
        g_ScriptContext.effectFlags &= ~2;
    }
    if (g_ScriptContext.effectFlags & 8) {
        effect->key2 = g_ScriptContext.effectKey;
        g_ScriptContext.effectKey = -1;
        g_ScriptContext.effectFlags &= ~8;
    }
    if (g_ScriptContext.effectFlags & 0x20) {
        effect->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~0x20;
    }
    if (g_ScriptContext.effectFlags & 4) {
        if (g_ScriptContext.effectOptions & 1) {
            effect->flags |= 0x4000;
        }
        g_ScriptContext.effectOptions = 0;
        g_ScriptContext.effectFlags &= ~4;
    }
}

Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *range)
{
    Effect *effect = (Effect *)EffectSystem_CreateWithCallback(kind, 1, (unsigned char *)FieldEffect_Add);
    if (effect) {
        Effect_ApplySpawnParams(effect);
        if (range->x != 0.0f || range->y != 0.0f) {
            switch (mode) {
            case 0:
                effect->updateCallback = FieldEffect_FadeByRange;
                effect->updateArg = range;
                break;
            case 1:
                effect->updateCallback = FieldEffect_FadeByRangeOnce;
                effect->updateArg = range;
                break;
            }
        }
    }
    return effect;
}

void Effect_UpdateFlags(Effect *effect)
{
    if (!(effect->flags & 0x20)) {
        unsigned short flag;
        flag = ((-0.00001f < effect->position.x < 0.00001f) && (-0.00001f < effect->position.y < 0.00001f) &&
                   (-0.00001f < effect->position.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~1) | flag;
        flag = ((-0.00001f < effect->rotation.x < 0.00001f) && (-0.00001f < effect->rotation.y < 0.00001f) &&
                   (-0.00001f < effect->rotation.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~2) | (flag << 1);
        flag = ((-0.00001f < effect->scale.x < 0.00001f) && (-0.00001f < effect->scale.y < 0.00001f) &&
                   (-0.00001f < effect->scale.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~4) | (flag << 2);
    }
    {
        unsigned short flag =
            (effect->color.x == 1.0f && effect->color.y == 1.0f && effect->color.z == 1.0f && effect->color.w == 1.0f)
                ? 0
                : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~0x10) | (flag << 4);
    }
}

void Effect_UpdateMatrix(Effect *effect)
{
    Mat4 rot, scale, combined, unused;
    Vec4 position;
    if (effect->flags & 0x20)
        return;
    if (effect->flags & 0x40)
        return;
    if ((effect->flags & 1) || (effect->flags & 2) || (effect->flags & 4)) {
        Vfpu_Mat4Identity(&rot);
        Vfpu_Mat4Identity(&scale);
        Vfpu_Mat4Identity(&combined);
        Vfpu_Mat4Identity(&unused);
        Mat4_ScaleRow0(&rot, &rot, effect->scale.x);
        Mat4_ScaleRow1(&rot, &rot, effect->scale.y);
        Mat4_ScaleRow2(&rot, &rot, effect->scale.z);
        Mat4_RotateYXZ(&scale, &scale, effect->rotation.x, effect->rotation.y, effect->rotation.z);
        Vfpu_Mat4Mul(&combined, &rot, &scale);
        position.x = effect->position.x;
        position.y = effect->position.y;
        position.z = effect->position.z;
        position.w = 0.0f;
        Vfpu_Mat4Translate(&effect->world, &combined, &position);
        Vfpu_Mat4Translate(&effect->local, &scale, &position);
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
    S_func_08954330_p0 *view = (S_func_08954330_p0 *)effect;
    view->time = 0.0;
    view->flags = 0;
    view->skeleton = 0;
    view->fFC = 0;
    view->f100 = 0;
    view->timeScale = 1.0;
    view->key2 = -1;
    Vfpu_Mat4Identity(&view->field_0x10);
    Vfpu_Mat4Identity(&view->field_0x50);
    Vfpu_Vec3Set(&view->field_0x108, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&view->field_0x114, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&view->field_0x120, 1.0, 1.0, 1.0);
    view->colorA = 1.0;
    view->colorB = 1.0;
    view->colorG = 1.0;
    view->colorR = 1.0;
    view->f140 = '\0';
    view->updateCallback = 0;
    view->drawCallback = 0;
    view->updateArg = 0;
    view->drawArg = 0;
}

int Effect_ClearTracks(Effect *effect)
{
    int result = (int)sceVfpuMemset((unsigned char *)((char *)effect + 146), -1, 0x40);
    effect->trackCount = 0;
    effect->lights = 0;
    return result;
}

void Effect_FreeTracks(Effect *effect)
{
    int lights;
    int index;
    void *cursor;

    index = 0;
    cursor = effect;
    do {
        EffectTrackPool_Free((*(short *)((char *)cursor + 0x92)));
        index += 1;
        cursor = (void *)((signed char *)cursor + 2);
    } while (index < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)effect + 0x92), -1, 0x40);
    lights = (*(int *)((char *)effect + 0xD8));
    (*(signed char *)((char *)effect + 0xD2)) = 0;
    if (lights != 0) {
        EffectHeap_Free((void *)lights);
        (*(int *)((char *)effect + 0xD8)) = 0;
    }
}

int Effect_Init(Effect *effect)
{
    EffectRef_Clear(effect);
    Effect_ResetTransform(effect);
    Effect_ClearTracks(effect);
    int skeleton = EffectHandle_New();
    effect->skeleton = skeleton;
    int handleFC = EffectHandle_New();
    effect->fFC = handleFC;
    int handle100 = EffectHandle_New();
    effect->f100 = handle100;
    return handle100;
}

void Effect_Release(Effect *effect)
{
    unsigned short refCount;
    void *pack;

    EffectHandle_Free((*(int *)((char *)effect + 0x100)));
    (*(int *)((char *)effect + 0x100)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xFC)));
    (*(int *)((char *)effect + 0xFC)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xF8)));
    (*(int *)((char *)effect + 0xF8)) = 0;
    if ((*(int *)((char *)effect + 0)) != 0) {
        pack = (*(void **)((char *)effect + 8));
        if ((int)(*(unsigned char *)((char *)effect + 0xD2)) > 0) {
            Effect_FreeTracks(effect);
        }
        refCount = (*(unsigned short *)((char *)pack + 0x1C));
        if ((int)refCount > 0) {
            (*(unsigned short *)((char *)pack + 0x1C)) = (unsigned short)(refCount - 1);
        }
        EffectPack_ReleaseIfUnused((EffectPack *)pack);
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

int Effect_Setup(Effect *effect, int data, int list, int id, int flag)
{
    O *view = (O *)effect;
    if (data == 0 || list == 0)
        return 0;
    view->a = data;
    view->t = 0.0f;
    view->b = list;
    view->c = id;
    view->d4 = 0;
    view->u.all = 0;
    view->u.f.f7 = func_089560A4(list);
    view->u.f.f8 = (unsigned short)flag;
    view->u.f.f11 = 0;
    view->u.f.f10 = 1;
    Effect_CreateTracks((Effect *)view);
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
        int status = (int)sceGuGetAllStatus();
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
            void *track = (void *)EffectTrackPool_Get(effect->trackIds[i]);
            if (track)
                EffectTrack_Draw((EffectTrack *)track, effect);
        }
        sceGuSetAllStatus((void *)status);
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

void Effect_AddLight(Effect *effect, Vec3 *position, Vec3 *color, float radiusSquared)
{
    if (((SubD8 *)effect->lights)->count < 8) {
        Ent28 *light = &((SubD8 *)effect->lights)->lights[((SubD8 *)effect->lights)->count];
        light->position = *position;
        light->color = *color;
        light->radiusSquared = radiusSquared;
        ((SubD8 *)effect->lights)->count++;
    }
}

void Effect_ClearTracksOf(EffectView *effectView)
{
    Effect_FreeTracks((Effect *)effectView);
}

void Effect_Delete(Effect *effect)
{
    if (!(effect == 0)) {
        effect->updateCallback = 0;
        effect->drawCallback = 0;
        effect->updateArg = 0;
        effect->drawArg = 0;
        effect->bone = 0;
        effect->target = 0;
        effect->fF4 = 0;
        effect->callbackFlags = 0;
    }
    EffectLists_Delete();
}

void Effect_RequestEnd(Effect *effect)
{
    effect->tag = 1;
}

void Effect_SetMatrix(Effect *effect, void *matrix)
{
    effect->flags = (effect->flags | 0x20);
    Vfpu_Mat4Copy((Mat44A *)((char *)effect + 16), (const Mat44A *)matrix);
    Vfpu_Mat4Copy((Mat44A *)((char *)effect + 80), (const Mat44A *)matrix);
}

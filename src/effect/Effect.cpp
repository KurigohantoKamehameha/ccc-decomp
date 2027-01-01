#include "game/byte_order.h"
#include "game/addr.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/effect_pack.h"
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
#include "game/gu.h"
#include "game/key_anim.h"

extern "C" {
unsigned char func_089560A4(Addr);
void EffectLists_Delete(Addr);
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
    if (g_ScriptContext.effectFlags & NEXT_EFFECT_POSITION) {
        effect->position = *(Vec3 *)&g_ScriptContext.effectPosition;
        effect->rotation = *(Vec3 *)&g_ScriptContext.effectRotation;
        g_ScriptContext.effectPosition = *(Vec3WA *)&zero;
        g_ScriptContext.effectRotation = *(Vec3WA *)&zero;
        g_ScriptContext.effectFlags &= ~NEXT_EFFECT_POSITION;
    } else if (g_ScriptContext.effectFlags & NEXT_EFFECT_MATRIX) {
        Effect_SetMatrix(effect, &g_ScriptContext.effectMatrix);
        g_ScriptContext.effectMatrix = *(MatrixRows *)&matrix;
        g_ScriptContext.effectFlags &= ~NEXT_EFFECT_MATRIX;
    }
    if (g_ScriptContext.effectFlags & NEXT_EFFECT_KEY) {
        effect->key2 = g_ScriptContext.effectKey;
        g_ScriptContext.effectKey = -1;
        g_ScriptContext.effectFlags &= ~NEXT_EFFECT_KEY;
    }
    if (g_ScriptContext.effectFlags & NEXT_EFFECT_TIME) {
        effect->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~NEXT_EFFECT_TIME;
    }
    if (g_ScriptContext.effectFlags & NEXT_EFFECT_OPTIONS) {
        if (g_ScriptContext.effectOptions & 1) {
            effect->flags |= EFFECT_DRAWN_BACK;
        }
        g_ScriptContext.effectOptions = 0;
        g_ScriptContext.effectFlags &= ~NEXT_EFFECT_OPTIONS;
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
    if (!(effect->flags & EFFECT_HAS_MATRIX)) {
        unsigned short flag;
        // Original bug: a < b < c compares the result of a < b, so only vectors that are
        // negative in every part count as zero. The scale is also compared with 0 instead of 1.
        flag = ((-0.00001f < effect->position.x < 0.00001f) && (-0.00001f < effect->position.y < 0.00001f) &&
                   (-0.00001f < effect->position.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~EFFECT_HAS_POSITION) | flag;
        flag = ((-0.00001f < effect->rotation.x < 0.00001f) && (-0.00001f < effect->rotation.y < 0.00001f) &&
                   (-0.00001f < effect->rotation.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~EFFECT_HAS_ROTATION) | (flag << 1);
        flag = ((-0.00001f < effect->scale.x < 0.00001f) && (-0.00001f < effect->scale.y < 0.00001f) &&
                   (-0.00001f < effect->scale.z < 0.00001f))
                   ? 0
                   : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~EFFECT_HAS_SCALE) | (flag << 2);
    }
    {
        unsigned short flag =
            (effect->color.x == 1.0f && effect->color.y == 1.0f && effect->color.z == 1.0f && effect->color.w == 1.0f)
                ? 0
                : 1;
        flag &= 1;
        effect->flags = (effect->flags & ~EFFECT_TINTED) | (flag << 4);
    }
}

void Effect_UpdateMatrix(Effect *effect)
{
    Mat4 rot, scale, combined, unused;
    Vec4 position;
    if (effect->flags & EFFECT_HAS_MATRIX)
        return;
    if (effect->flags & EFFECT_KEEPS_MATRIX)
        return;
    if ((effect->flags & EFFECT_HAS_POSITION) || (effect->flags & EFFECT_HAS_ROTATION) ||
        (effect->flags & EFFECT_HAS_SCALE)) {
        Vfpu_Mat4Identity(&rot);
        Vfpu_Mat4Identity(&scale);
        Vfpu_Mat4Identity(&combined);
        Vfpu_Mat4Identity(&unused);
        Mat4_ScaleRow0(&rot, (Vec4A *)&rot, effect->scale.x);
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

void Effect_ResetTransform(Effect *effect)
{
    effect->time = 0.0;
    effect->flags = 0;
    effect->skeleton = 0;
    effect->fFC = 0;
    effect->f100 = 0;
    effect->timeScale = 1.0;
    effect->key2 = -1;
    Vfpu_Mat4Identity(&effect->world);
    Vfpu_Mat4Identity(&effect->local);
    Vfpu_Vec3Set(&effect->position, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&effect->rotation, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&effect->scale, 1.0, 1.0, 1.0);
    effect->color.w = 1.0;
    effect->color.z = 1.0;
    effect->color.y = 1.0;
    effect->color.x = 1.0;
    effect->f140 = 0;
    effect->updateCallback = 0;
    effect->drawCallback = 0;
    effect->updateArg = 0;
    effect->drawArg = 0;
}

Addr Effect_ClearTracks(Effect *effect)
{
    Addr result = (Addr)sceVfpuMemset((unsigned char *)effect->trackIds, -1, sizeof(effect->trackIds));
    effect->trackCount = 0;
    effect->lights = 0;
    return result;
}

void Effect_FreeTracks(Effect *effect)
{
    EffectLightList *lights;
    int index;

    index = 0;
    do {
        EffectTrackPool_Free(effect->trackIds[index]);
        index += 1;
    } while (index < 0x20);
    sceVfpuMemset((unsigned char *)effect->trackIds, -1, sizeof(effect->trackIds));
    lights = effect->lights;
    effect->trackCount = 0;
    if (lights != 0) {
        EffectHeap_Free(lights);
        effect->lights = 0;
    }
}

Addr Effect_Init(Effect *effect)
{
    EffectRef_Clear(effect);
    Effect_ResetTransform(effect);
    Effect_ClearTracks(effect);
    Addr skeleton = EffectHandle_New();
    effect->skeleton = skeleton;
    Addr handleFC = EffectHandle_New();
    effect->fFC = handleFC;
    Addr handle100 = EffectHandle_New();
    effect->f100 = handle100;
    return handle100;
}

void Effect_Release(Effect *effect)
{
    unsigned short refCount;
    EffectPack *pack;

    EffectHandle_Free(effect->f100);
    effect->f100 = 0;
    EffectHandle_Free(effect->fFC);
    effect->fFC = 0;
    EffectHandle_Free(effect->skeleton);
    effect->skeleton = 0;
    if (effect->data != 0) {
        pack = effect->pack;
        if ((int)effect->trackCount > 0) {
            Effect_FreeTracks(effect);
        }
        refCount = pack->refCount;
        if ((int)refCount > 0) {
            pack->refCount = (unsigned short)(refCount - 1);
        }
        EffectPack_ReleaseIfUnused(pack);
        EffectRef_Clear(effect);
    }
}

struct EffectSetupView {
    int data;
    int list;
    int pack;
    float time;
    char pad[0x90 - 0x10];

    union {
        short all;

        struct {
            BITS7(unsigned short, lo : 7, f7 : 1, f8 : 1, f9 : 1, f10 : 1, f11 : 1, hi : 4);
        } f;
    } flags;

    char pad2[0xD4 - 0x92];
    int tag;
};

int Effect_Setup(Effect *effect, Addr data, Addr list, Addr id, int flag)
{
    EffectSetupView *view = (EffectSetupView *)effect;
    if (data == 0 || list == 0)
        return 0;
    view->data = data;
    view->time = 0.0f;
    view->list = list;
    view->pack = id;
    view->tag = 0;
    view->flags.all = 0;
    view->flags.f.f7 = func_089560A4(list);
    view->flags.f.f8 = (unsigned short)flag;
    view->flags.f.f11 = 0;
    view->flags.f.f10 = 1;
    Effect_CreateTracks((Effect *)view);
    return 1;
}

void Effect_Update(Effect *effect, float dt)
{
    if (effect->updateCallback && !(effect->callbackFlags & EFFECT_CALLBACK_AFTER_UPDATE)) {
        if (!((int (*)(Effect *, void *))effect->updateCallback)(effect, effect->updateArg))
            return;
    }
    if (effect->trackCount && !(effect->flags & EFFECT_PAUSED)) {
        int active = 0;
        int i;
        dt = effect->timeScale * dt;
        Effect_UpdateFlags(effect);
        Effect_UpdateMatrix(effect);
        if (effect->lights) {
            effect->lights->count = 0;
        }
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(effect);
        for (i = 0; i < 0x20; i++) {
            struct EffectTrack *track = (EffectTrack *)EffectTrackPool_Get(effect->trackIds[i]);
            if (track) {
                if (effect->flags & EFFECT_ENDING) {
                    track->flags |= EFFECT_TRACK_ENDING;
                }
                if (EffectTrack_Update((EffectTrackView *)track, (unsigned int)effect->time, (Addr)effect->data, dt)) {
                    active++;
                }
            }
        }
        if (!active) {
            if (effect->flags & EFFECT_DELETED_AT_END) {
                Effect_Delete(effect);
                return;
            }
            Effect_FreeTracks(effect);
        }
        effect->time += dt;
    }
    if (effect->updateCallback && (effect->callbackFlags & EFFECT_CALLBACK_AFTER_UPDATE)) {
        ((int (*)(Effect *, void *))effect->updateCallback)(effect, effect->updateArg);
    }
}

void Effect_Draw(Effect *effect)
{
    int ok = 1;
    if (effect->drawCallback)
        ok = ((int (*)(Effect *, Addr))effect->drawCallback)(effect, effect->drawArg);
    if (ok && (effect->flags & EFFECT_VISIBLE) && effect->trackCount) {
        int i = 0;
        Addr status = (Addr)sceGuGetAllStatus();
        sceGuSetStatus(GU_ALPHA_TEST, 1);
        sceGuAlphaFunc(GU_GREATER_EQUAL, 0, 0xFF);
        sceGuSetStatus(GU_DEPTH_TEST, 1);
        sceGuSetStatus(GU_SCISSOR_TEST, 1);
        sceGuSetStatus(GU_STENCIL_TEST, 0);
        sceGuSetStatus(GU_BLEND, 1);
        sceGuSetStatus(GU_CULL_FACE, 0);
        sceGuSetStatus(GU_DITHER, 0);
        sceGuSetStatus(GU_FOG, 0);
        sceGuSetStatus(GU_TEXTURE, 0);
        sceGuSetStatus(GU_LIGHTING, 0);
        sceGuSetStatus(GU_LIGHT0, 0);
        sceGuSetStatus(GU_LIGHT1, 0);
        sceGuSetStatus(GU_LIGHT2, 0);
        sceGuSetStatus(GU_LIGHT3, 0);
        sceGuSetStatus(GU_FRAGMENT_2X, 0);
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

void Effect_AddLight(Effect *effect, Vec3 *position, Vec3 *color, float radiusSquared)
{
    if (effect->lights->count < 8) {
        EffectLight *light = &effect->lights->lights[effect->lights->count];
        light->position = *position;
        light->color = *color;
        light->radiusSquared = radiusSquared;
        effect->lights->count++;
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
        effect->boneFlags = 0;
        effect->callbackFlags = 0;
    }
    EffectLists_Delete((Addr)effect);
}

void Effect_RequestEnd(Effect *effect)
{
    effect->tag = 1;
}

void Effect_SetMatrix(Effect *effect, void *matrix)
{
    effect->flags = (effect->flags | EFFECT_HAS_MATRIX);
    Vfpu_Mat4Copy((Mat44A *)&effect->world, (const Mat44A *)matrix);
    Vfpu_Mat4Copy((Mat44A *)&effect->local, (const Mat44A *)matrix);
}

void Effect_CreateTracks(Effect *effect)
{
    EffectTrackEntry *list = (EffectTrackEntry *)effect->list;
    EffectTrackEntry *entry = list;
    float *lightPos = 0;
    int hasLight;
    int i;
    if (EffectList_GetLightOffset(entry))
        lightPos = (float *)((char *)effect->data + EffectList_GetLightOffset(list));
    hasLight = 0;
    i = 0;
    while (entry->id != KEY_FRAME_END) {
        if (i < 0x20) {
            int trackId = EffectTrackPool_New((Addr)effect->data, (Addr)entry);
            if (trackId >= 0) {
                effect->trackIds[i] = trackId;
                effect->trackCount++;
            }
            if (entry->hasLight && !hasLight)
                hasLight = 1;
        }
        entry++;
        i++;
    }
    if (hasLight) {
        effect->lights = (EffectLightList *)EffectHeap_New(0xF0);
        if (lightPos) {
            effect->lights->position.x = lightPos[0];
            effect->lights->position.y = lightPos[1];
            effect->lights->position.z = lightPos[2];
        }
    }
}

float Effect_GetMaxLife(Effect *effect)
{
    float maxLife = 0.0f;
    int i;
    if (effect->trackCount > 0) {
        for (i = 0; i < 0x20; i++) {
            Addr track = EffectTrackPool_Get(effect->trackIds[i]);
            if (track) {
                float life = EffectTrack_GetMaxLife((void *)track);
                if (!(life <= maxLife))
                    maxLife = life;
            }
        }
    }
    return maxLife;
}

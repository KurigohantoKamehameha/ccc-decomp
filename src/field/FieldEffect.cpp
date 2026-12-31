#include "game/addr.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_obj.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/actor_flags.h"
#include "game/actor_fade.h"

extern "C" {
extern int EffectBone_FollowActor(Addr, int);
extern int EffectBone_Follow(Addr, int);
extern int EffectBone_Place(Addr, int);
Mat44A EffectBone_GetTranslation(Effect *);
}

int FieldEffect_PlaceOnBone(Effect *effect, int arg1)
{
    Mat4 matrix;
    Vfpu_Mat4Identity(&matrix);
    if (effect) {
        Mat4 normalized;
        Model_GetWorldMatrixById(&((Actor *)effect->target)->model, effect->bone, &matrix);
        Mat4_Set((Mat4A *)normalized.m, matrix.m[0], matrix.m[1], matrix.m[2], matrix.m[3], matrix.m[4], matrix.m[5],
            matrix.m[6], matrix.m[7], matrix.m[8], matrix.m[9], matrix.m[10], matrix.m[11], matrix.m[12], matrix.m[13],
            matrix.m[14], matrix.m[15]);
        Mat4_NormalizeAxes(&normalized);
        {
            Mat4 *q = &normalized;
            matrix = *q;
        }
    }
    Effect_SetMatrix(effect, &matrix);
    return 1;
}

int FieldEffect_UpdateDistanceFade(void *effect, int kind, float dist)
{
    Vec4 color;
    Vec3WA delta;
    Vec3WA pos;
    Vec3WA t;
    Vec3WA u;
    Vec3WA *pu = &u;
    void *actor;
    int result = 1;
    void *target = Actor_FindByKind(g_Camera->actorKind);
    actor = ((Effect *)effect)->target;
    if (dist < 0.0f || !actor)
        return 0;
    switch (kind) {
    case EFFECT_ATTACH_FOLLOW_ACTOR:
    case EFFECT_ATTACH_FOLLOW_BONE:
    case EFFECT_ATTACH_FOLLOW_BONE_FIELD:
    case EFFECT_ATTACH_MOVE_PARTICLES_FIELD: {
        Vec3WA *p = Actor_BackupPos((Actor *)actor);
        if (p)
            t = *p;
        pos = t;
    } break;
    case EFFECT_ATTACH_PLACE_ONCE:
        pos.x = ((Effect *)effect)->world.m[12];
        pos.y = ((Effect *)effect)->world.m[13];
        pos.z = ((Effect *)effect)->world.m[14];
        break;
    }
    float x = pos.x, y = pos.y, z = pos.z;
    if (target)
        Actor_GetPos((Actor *)target, &delta);
    else {
        GameCamera *camera = g_Camera;
        u.x = camera->target.x;
        u.y = camera->target.y;
        u.z = camera->target.z;
        delta = u;
    }
    delta.x -= x;
    delta.y -= y;
    delta.z -= z;
    float alpha = (dist - Vfpu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z)) / 5.0f;
    if (alpha > 1.0f)
        alpha = 1.0f;
    else if (alpha <= 0.0f)
        alpha = 0.0f;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = alpha;
    ((Effect *)effect)->color = color;
    if (alpha == 0.0f) {
        ((Effect *)effect)->drawCallback = (void *)FieldEffect_SkipDraw;
        result = 0;
    } else
        ((Effect *)effect)->drawCallback = 0;
    return result;
}

void FieldEffect_Clear(void)
{
    EffectSlots_Clear();
}

void FieldEffect_SpawnAt(int id, Vec3WA *pos)
{
    EffectSlots_SpawnAt(id, (Vec3 *)pos);
}

Effect *FieldEffect_Attach(Actor *actor, int id, int bone, int mode, float range)
{
    return EffectSlots_Attach(actor, id, bone, mode, range);
}

void FieldEffect_Spawn(Addr id)
{
    EffectSlots_Spawn((void *)id);
}

void FieldEffect_Add(Effect *effect)
{
    EffectSlots_Add(effect);
}

void FieldEffect_DeleteById(int id)
{
    EffectSlots_DeleteById(id);
}

void FieldEffect_DeleteByKey2(int key)
{
    EffectSlots_DeleteByKey2(key);
}

void FieldEffect_DeleteFirstByActor(const char *name, int id)
{
    EffectSlots_DeleteFirstByActor(name, id);
}

void FieldEffect_DeleteEventEffects(void)
{
    EffectSlots_DeleteEventEffects();
}

void FieldEffect_DeleteByTarget(Addr target)
{
    EffectSlots_DeleteByTarget(target);
}

void FieldEffect_Delete(Addr effect)
{
    EffectSlots_Delete((void *)effect);
}

int FieldEffect_CountById(int id)
{
    return EffectSlots_CountById(id);
}

int FieldEffect_CountByActor(const char *name)
{
    return EffectSlots_CountByActor(name);
}

Effect *FieldEffect_GetById(int id, int index)
{
    return EffectSlots_GetById(id, index);
}

Effect *FieldEffect_GetByActor(const char *name, int index)
{
    return EffectSlots_GetByActor(name, index);
}

Effect *FieldEffect_FindById(int id)
{
    return EffectSlots_FindById(id);
}

Effect *FieldEffect_FindByKey2(int key)
{
    return EffectSlots_FindByKey2(key);
}

void FieldEffect_RemoveFinished(void)
{
    EffectSlots_RemoveFinished();
}

int FieldEffect_UpdateMode3(Addr effect, float *range)
{
    int faded = 1;
    int moved = EffectBone_FollowActor(effect, 0);
    if (range)
        faded = FieldEffect_UpdateDistanceFade((void *)effect, EFFECT_ATTACH_FOLLOW_ACTOR, *range);
    return moved != 0 && faded != 0;
}

int FieldEffect_UpdateMode4(Addr effect, float *range)
{
    int faded = 1;
    int moved = EffectBone_Follow(effect, 0);
    if (range)
        faded = FieldEffect_UpdateDistanceFade((void *)effect, EFFECT_ATTACH_FOLLOW_BONE, *range);
    return moved != 0 && faded != 0;
}

int FieldEffect_UpdateMode5(Addr effect, float *range)
{
    int faded = 1;
    int moved = EffectBone_Place(effect, 0);
    if (range)
        faded = FieldEffect_UpdateDistanceFade((void *)effect, EFFECT_ATTACH_PLACE_ONCE, *range);
    return moved != 0 && faded != 0;
}

int FieldEffect_UpdateMode6(Addr effect, float *range)
{
    int faded = 1;
    int moved = FieldEffect_PlaceOnBone((Effect *)effect, 0);
    if (range)
        faded = FieldEffect_UpdateDistanceFade((void *)effect, EFFECT_ATTACH_FOLLOW_BONE_FIELD, *range);
    return moved != 0 && faded != 0;
}

int FieldEffect_UpdateMode7(Addr effect, float *range)
{
    int faded = 1;
    int moved = FieldEffect_MoveParticles((void *)effect, 0);
    if (range)
        faded = FieldEffect_UpdateDistanceFade((void *)effect, EFFECT_ATTACH_MOVE_PARTICLES_FIELD, *range);
    return moved != 0 && faded != 0;
}

int FieldEffect_MoveParticles(void *effect, int arg1)
{
    if (!((Effect *)effect))
        return 1;
    Mat44A translation = EffectBone_GetTranslation((Effect *)effect);
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Effect *)effect);
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        EffectTrack *track = (EffectTrack *)EffectTrackPool_Get(((Effect *)effect)->trackIds[i]);
        if (!track)
            continue;
        for (int j = 0; j < track->emitterCount; j++) {
            Emitter *emitter = (Emitter *)EmitterPool_Get(track->emitterIds[j]);
            if (!emitter)
                continue;
            for (Particle *particle = ParticleList_First(&emitter->particles); particle;
                particle = ParticleList_Next(&emitter->particles)) {
                Mat44A attach;
                if (particle->state & PARTICLE_DEAD)
                    continue;
                if (particle->flags & PARTICLE_NEW) {
                    particle->flags |= PARTICLE_ATTACHED;
                    particle->attachMatrix = translation;
                }
                Vfpu_Mat4Copy(&attach, &particle->attachMatrix);
                Mat44A *matrix = (Mat44A *)ParticlePool_GetMatrix(particle->node);
                if (matrix && (particle->flags & PARTICLE_ATTACHED)) {
                    matrix->m[3][0] = matrix->m[3][0] - ((Effect *)effect)->world.m[12] + attach.m[3][0];
                    matrix->m[3][1] = matrix->m[3][1] - ((Effect *)effect)->world.m[13] + attach.m[3][1];
                    matrix->m[3][2] = matrix->m[3][2] - ((Effect *)effect)->world.m[14] + attach.m[3][2];
                    if (particle->model) {
                        EffectModel_SetPosition(
                            (EffectModel *)particle->model, matrix->m[3][0], matrix->m[3][1], matrix->m[3][2]);
                        EffectModel_SetRotation((EffectModel *)particle->model, matrix);
                        EffectModel_UpdateMatrix((EffectModel *)particle->model);
                    }
                    changed = 1;
                }
            }
            if (changed)
                Emitter_BuildQuads(emitter);
        }
    }
    ((Effect *)effect)->world.m[12] = translation.m[3][0];
    ((Effect *)effect)->world.m[13] = translation.m[3][1];
    ((Effect *)effect)->world.m[14] = translation.m[3][2];
    ((Effect *)effect)->flags |= EFFECT_KEEPS_MATRIX;
    return 1;
}

int FieldEffect_SkipDraw(void)
{
    return 0;
}

static inline int check_flags(struct Effect *a0, struct Actor *p1)
{
    int flag = 1;
    if (a0->key != 0x022C5000 && (p1->flags & ACTOR_UNLINKED))
        flag = 0;
    if (p1->stateFlags & ACTOR_STATE_DISABLED)
        flag = 0;
    if (!(g_GameState.flags & GAME_DUNGEON)) {
        if (!(p1->flags & ACTOR_ALWAYS_ACTIVE) && (p1->flags & ACTOR_CULLED) && !Event_IsActive())
            flag = 0;
    } else {
        if (!(p1->flags & ACTOR_ALWAYS_ACTIVE) && (p1->flags & ACTOR_CULLED))
            flag = 0;
    }
    return flag;
}

int FieldEffect_FollowActor(Effect *effect, Actor *actor)
{
    struct Actor *target = actor;
    int flag = check_flags(effect, target);
    struct Vec4A color;
    struct Vec4A *pc = &color;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f - (float)target->fadeStep / (float)ACTOR_FADE_STEPS;
    (*(Vec4A *)&effect->color) = color;
    if (effect->flags & EFFECT_HAS_MATRIX) {
        struct Mat44A matrix;
        memcpy(&matrix, ((Mat44A *)&target->right), 0x40);
        matrix.m[3][0] += effect->position.x;
        matrix.m[3][1] += effect->position.y;
        matrix.m[3][2] += effect->position.z;
        Effect_SetMatrix(effect, &matrix);
    }
    if (!flag || target->fadeStep == ACTOR_FADE_STEPS) {
        effect->drawCallback = FieldEffect_SkipDraw;
        switch (target->hidden) {
        case 0:
            return 1;
        }
    } else {
        effect->drawCallback = 0;
        switch (target->hidden) {
        case 0:
            return 1;
        }
    }
    return 0;
}

static inline int check_flags(struct Actor *p1)
{
    int flag = 1;
    if (p1->stateFlags & ACTOR_STATE_NO_FOLLOW_EFFECT)
        flag = 0;
    if (p1->flags & ACTOR_UNLINKED)
        flag = 0;
    if (Event_IsActive())
        flag = 0;
    if (!(p1->flags & ACTOR_ALWAYS_ACTIVE) && (p1->flags & ACTOR_CULLED) && !Event_IsActive())
        flag = 0;
    return flag;
}

int FieldEffect_FollowActorAlways(Effect *effect, Actor *actor)
{
    struct Actor *target = actor;
    int flag = check_flags(target);
    struct Vec4A color;
    struct Vec4A *pc = &color;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f - (float)target->fadeStep / (float)ACTOR_FADE_STEPS;
    (*(Vec4A *)&effect->color) = color;
    if (effect->flags & EFFECT_HAS_MATRIX) {
        struct Mat44A matrix;
        memcpy(&matrix, ((Mat44A *)&target->right), 0x40);
        matrix.m[3][0] += effect->position.x;
        matrix.m[3][1] += effect->position.y;
        matrix.m[3][2] += effect->position.z;
        Effect_SetMatrix(effect, &matrix);
    }
    if (!flag || target->fadeStep == ACTOR_FADE_STEPS) {
        effect->drawCallback = FieldEffect_SkipDraw;
        switch (target->hidden) {
        case 0:
            return 1;
        }
    } else {
        effect->drawCallback = 0;
        switch (target->hidden) {
        case 0:
            return 1;
        }
    }
    return 0;
}

typedef struct FadeRange {
    float distance;
    float radius;
} FadeRange;

int FieldEffect_UpdateFadeRange(Effect *effect, void *arg)
{
    FadeRange *range = (FadeRange *)arg;
    Vec4A color;
    Vec3WA pos;
    Vec3WA tmp;
    Vec4A *pc = &color;
    Vec3WA *pt = &tmp;
    void *actor;
    float alpha;
    int result = 1;
    actor = Actor_FindByKind(g_Camera->actorKind);
    if (actor) {
        Actor_GetPos((Actor *)actor, &pos);
    } else {
        tmp.x = g_Camera->target.x;
        tmp.y = g_Camera->target.y;
        tmp.z = g_Camera->target.z;
        pos = tmp;
    }
    pos.x -= effect->position.x;
    pos.y -= effect->position.y;
    pos.z -= effect->position.z;
    alpha = (range->distance - Vfpu_Sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z)) / 5.0f;
    if (alpha > 1.0f)
        alpha = 1.0f;
    else if (alpha <= 0.0f)
        alpha = 0.0f;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = alpha;
    (*(Vec4A *)&effect->color) = color;
    if (alpha == 0.0f || !Camera_TestSphere(&g_Camera->camera, &effect->position, range->radius)) {
        effect->drawCallback = (void *)FieldEffect_SkipDraw;
        result = 0;
    } else {
        effect->drawCallback = 0;
    }
    return result;
}

static inline void SetWhite(Vec4 *out, const FieldObj *obj)
{
    Vec4 c;
    c.x = 1.0f;
    c.y = 1.0f;
    c.z = 1.0f;
    c.w = obj->alpha;
    *out = c;
}

int FieldEffect_FollowObj(Effect *effect, void *objArg)
{
    FieldObj *obj = (FieldObj *)objArg;
    effect->position = *(Vec3 *)&obj->position;
    effect->rotation = *(Vec3 *)&obj->rotation;
    SetWhite(&effect->color, obj);
    if (obj->flags & FIELD_OBJ_DISABLED) {
        effect->drawCallback = (void *)FieldEffect_SkipDraw;
        return 0;
    }
    effect->drawCallback = 0;
    return 1;
}

int FieldEffect_UpdateTimeScale(Effect *effect, void *scaleArg)
{
    effect->timeScale = *(float *)scaleArg;
    return 1;
}

void FieldEffect_SpawnWithAlpha(int alphaStep)
{
    struct Effect *effect = (Effect *)EffectSystem_CreateWithCallback(0x22C3001, 1, (unsigned char *)FieldEffect_Add);
    if (effect) {
        Vec4 color;
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = (float)alphaStep * 0.25f;
        effect->color = color;
    }
}

void FieldEffect_SetScaleById(int id, float scale)
{
    Effect *effect = FieldEffect_FindById(id);
    if (effect) {
        Vec3 vec;
        vec.x = scale;
        vec.y = scale;
        vec.z = scale;
        effect->scale = vec;
    }
}

void FieldEffect_SetScaleByKey2(int key, float scale)
{
    Effect *effect = FieldEffect_FindByKey2(key);
    if (effect) {
        Vec3 vec;
        vec.x = scale;
        vec.y = scale;
        vec.z = scale;
        effect->scale = vec;
    }
}

void FieldEffect_FadeByRange(Effect *effect, void *arg)
{
    FieldEffect_UpdateFadeRange(effect, arg);
}

int FieldEffect_FadeByRangeOnce(Effect *effect, void *arg)
{
    FieldEffect_UpdateFadeRange(effect, arg);
    return 1;
}

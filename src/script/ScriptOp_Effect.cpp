#include "game/ref.h"
#include "game/addr.h"
#include "game/vec_copy.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/effect.h"
#include "game/actor_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/actor.h"
#include "game/field_effect_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/script_context_globals.h"
#include "game/model_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"
#include "game/collision.h"

using namespace vec_ops;

struct EffectView : Effect {
    void SetPaused(bool paused) { flags = (flags & ~EFFECT_PAUSED) | (paused << 13); }
};

#define F(k) (((float *)script->pc)[k])

inline void Scale(void *matrix, const Vec4A *scale)
{
    Mat4A scaling;
    Vfpu_Mat4Identity(&scaling);
    scaling.m[0] = scale->x;
    scaling.m[5] = scale->y;
    scaling.m[10] = scale->z;
    Vfpu_Mat4Mul(matrix, matrix, &scaling);
}

FORCE_INLINE void SetResult(Script *script, Addr value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void SetZero(Vec3WA &target, Vec3WA &zero)
{
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    target = zero;
}

FORCE_INLINE void ClearVector(Vec3WA &target)
{
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
}

FORCE_INLINE void SetPositionNear(Script *script, const Vec3WA &origin)
{
    g_ScriptContext.effectPosition.x = origin.x + F(0);
    g_ScriptContext.effectPosition.y = origin.y + F(1);
    g_ScriptContext.effectPosition.z = origin.z + F(2);
}

FORCE_INLINE void SetPositionToBone(const MatrixRows &bone)
{
    g_ScriptContext.effectPosition.x = bone.position.x;
    g_ScriptContext.effectPosition.y = bone.position.y;
    g_ScriptContext.effectPosition.z = bone.position.z;
}

FORCE_INLINE EffectView *CreateEffect(int id)
{
    return (EffectView *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)FieldEffect_Add);
}

FORCE_INLINE EffectView *SpawnEffect(int id)
{
    EffectView *effect = CreateEffect(id);
    if (effect)
        Effect_ApplySpawnParams(effect);
    return effect;
}

FORCE_INLINE void SetUpdate(Effect *effect, void *callback, void *arg)
{
    effect->updateCallback = callback;
    effect->updateArg = arg;
}

FORCE_INLINE void FollowActor(Effect *effect, int id, Actor *actor)
{
    if (id == 0x11F4000) {
        effect->updateCallback = (void *)FieldEffect_FollowActorAlways;
        effect->updateArg = actor;
    } else {
        effect->updateCallback = (void *)FieldEffect_FollowActor;
        effect->updateArg = actor;
    }
}

FORCE_INLINE EffectView *FindEffect(int id)
{
    EffectView *effect;
    if (g_ScriptContext.effectFlags & FIND_EFFECT_BY_KEY) {
        effect = (EffectView *)FieldEffect_FindByKey2(id);
        g_ScriptContext.effectFlags &= ~FIND_EFFECT_BY_KEY;
    } else {
        effect = (EffectView *)FieldEffect_FindById(id);
    }
    return effect;
}

FORCE_INLINE void DeleteByIdOrKey(int id)
{
    if (g_ScriptContext.effectFlags & FIND_EFFECT_BY_KEY) {
        FieldEffect_DeleteByKey2(id);
        g_ScriptContext.effectFlags &= ~FIND_EFFECT_BY_KEY;
    } else {
        FieldEffect_DeleteById(id);
    }
}

FORCE_INLINE void SetPositionNearObject(Script *script)
{
    g_ScriptContext.effectPosition.x = g_ScriptContext.object->position.x + F(0);
    g_ScriptContext.effectPosition.y = g_ScriptContext.object->position.y + F(1);
    g_ScriptContext.effectPosition.z = g_ScriptContext.object->position.z + F(2);
}

FORCE_INLINE void ResetEffectPlace()
{
    Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
    g_ScriptContext.effectPosition.x = g_ScriptContext.effectMatrix.position.x = 0.0f;
    g_ScriptContext.effectPosition.y = g_ScriptContext.effectMatrix.position.y = 0.0f;
    g_ScriptContext.effectPosition.z = g_ScriptContext.effectMatrix.position.z = 0.0f;
}

FORCE_INLINE void SetPosition(Script *script)
{
    g_ScriptContext.effectPosition.x = F(0);
    g_ScriptContext.effectPosition.y = F(1);
    g_ScriptContext.effectPosition.z = F(2);
}

FORCE_INLINE void SetEffectPosition(Script *script)
{
    SetPosition(script);
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectPositionByActor(Script *script, Vec3WA &position, Vec3WA &zero)
{
    if (g_ScriptContext.actor) {
        Actor_GetPos(g_ScriptContext.actor, &position);
        SetPositionNear(script, position);
    } else {
        SetZero(g_ScriptContext.effectPosition, zero);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectPositionByObject(Script *script, Vec3WA &zero)
{
    if (g_ScriptContext.object) {
        SetPositionNearObject(script);
    } else {
        SetZero(g_ScriptContext.effectPosition, zero);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectPositionToActorBone(int *&boneId, MatrixRows &bone, Vec3WA &zero)
{
    if (g_ScriptContext.actor) {
        Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *boneId, &bone);
        SetPositionToBone(bone);
    } else {
        SetZero(g_ScriptContext.effectPosition, zero);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectPositionOnFloor(Script *script, Vec3WA &top, Vec3WA &bottom, Vec3WA &hit, Vec3WA &zero)
{
    if (g_ScriptContext.object) {
        SetPositionNearObject(script);
        top.x = g_ScriptContext.effectPosition.x;
        top.y = g_ScriptContext.effectPosition.y + 100.0f;
        top.z = g_ScriptContext.effectPosition.z;
        bottom.x = g_ScriptContext.effectPosition.x;
        bottom.y = g_ScriptContext.effectPosition.y - 100.0f;
        bottom.z = g_ScriptContext.effectPosition.z;
        if (CollisionData_RayCast(
                (CollisionMesh *)BgField_GetCollision(), &top, &bottom, COLLISION_FLOOR, 1, (Vec4A *)&hit, 0, 0, 0))
            g_ScriptContext.effectPosition.y = hit.y;
    } else {
        SetZero(g_ScriptContext.effectPosition, zero);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectMatrixToActorBone(int *&boneId, Vec4A &position, Vec4A &scale)
{
    if (g_ScriptContext.actor) {
        Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *boneId, &g_ScriptContext.effectMatrix);
        position = g_ScriptContext.effectMatrix.position;
        scale.x = 100.0f;
        scale.y = 100.0f;
        scale.z = 100.0f;
        scale.w = 100.0f;
        Scale(&g_ScriptContext.effectMatrix, &scale);
        g_ScriptContext.effectMatrix.position = position;
    } else {
        Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_MATRIX;
}

FORCE_INLINE void SetEffectPositionByPartner(Script *script, Vec3WA &position)
{
    if (g_ScriptContext.actor->partner) {
        Actor_GetPos(g_ScriptContext.actor->partner, &position);
        SetPositionNear(script, position);
    } else {
        ClearVector(g_ScriptContext.effectPosition);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void SetEffectPositionToPartnerBone(int *&boneId, MatrixRows &bone, Vec3WA &zero)
{
    if (g_ScriptContext.actor->partner) {
        Model_GetWorldMatrixById(&g_ScriptContext.actor->partner->model, *boneId, &bone);
        SetPositionToBone(bone);
    } else {
        SetZero(g_ScriptContext.effectPosition, zero);
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
}

FORCE_INLINE void ResetEffectMatrix(Script *script)
{
    Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
    SetPosition(script);
    g_ScriptContext.effectFlags |= NEXT_EFFECT_MATRIX;
}

FORCE_INLINE void SetEffectMatrixByActorBone(int *&boneId, MatrixRows &bone)
{
    if (g_ScriptContext.actor) {
        Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *boneId, &bone);
        g_ScriptContext.effectPosition.x = bone.position.x - g_ScriptContext.actor->position.x;
        g_ScriptContext.effectPosition.y = bone.position.y - g_ScriptContext.actor->position.y;
        g_ScriptContext.effectPosition.z = bone.position.z - g_ScriptContext.actor->position.z;
        memcpy(&g_ScriptContext.effectMatrix, &g_ScriptContext.actor->right, 0x40);
    } else {
        ResetEffectPlace();
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_MATRIX;
}

FORCE_INLINE void SetEffectMatrixByPartnerBone(int *&boneId, MatrixRows &bone)
{
    if (g_ScriptContext.actor->partner) {
        Model_GetWorldMatrixById(&g_ScriptContext.actor->partner->model, *boneId, &bone);
        g_ScriptContext.effectPosition.x = g_ScriptContext.effectMatrix.position.x =
            bone.position.x - g_ScriptContext.actor->partner->position.x;
        g_ScriptContext.effectPosition.y = g_ScriptContext.effectMatrix.position.y =
            bone.position.y - g_ScriptContext.actor->partner->position.y;
        g_ScriptContext.effectPosition.z = g_ScriptContext.effectMatrix.position.z =
            bone.position.z - g_ScriptContext.actor->partner->position.z;
        memcpy(&g_ScriptContext.effectMatrix, &g_ScriptContext.actor->partner->right, 0x40);
    } else {
        ResetEffectPlace();
    }
    g_ScriptContext.effectFlags |= NEXT_EFFECT_MATRIX;
}

FORCE_INLINE void SetEffectPositionByTarget(Script *script)
{
    if (g_ScriptContext.actor && g_ScriptContext.actor->nearestTarget) {
        g_ScriptContext.effectPosition.x = g_ScriptContext.actor->nearestTarget->position.x + F(0);
        g_ScriptContext.effectPosition.y = g_ScriptContext.actor->nearestTarget->position.y + F(1);
        g_ScriptContext.effectPosition.z = g_ScriptContext.actor->nearestTarget->position.z + F(2);
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    } else {
        // Original bug: also comes here without an actor and then reads address 0.
        g_ScriptContext.effectPosition.x = g_ScriptContext.actor->position.x + F(0);
        g_ScriptContext.effectPosition.y = g_ScriptContext.actor->position.y + F(1);
        g_ScriptContext.effectPosition.z = g_ScriptContext.actor->position.z + F(2);
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    }
}

FORCE_INLINE void SetEffectPositionTowardTarget(Script *script, Vec3WA &direction, Vec3WA &delta, Vec3WA &offset)
{
    if (g_ScriptContext.actor && g_ScriptContext.actor->nearestTarget) {
        Sub(delta, g_ScriptContext.actor->nearestTarget->position, g_ScriptContext.actor->position);
        direction = delta;
        Normalize(delta, direction);
        direction = delta;
        Vec3WA *origin = &g_ScriptContext.actor->position;
        Scale(offset, direction, F(0));
        Add(delta, *origin, offset);
        g_ScriptContext.effectPosition = delta;
        g_ScriptContext.effectPosition.y += F(1);
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    } else {
        float yaw = Actor_GetYaw(g_ScriptContext.actor);
        g_ScriptContext.effectPosition.x = g_ScriptContext.actor->position.x + sinf(yaw) * F(0);
        g_ScriptContext.effectPosition.y = g_ScriptContext.actor->position.y + F(1);
        float actorZ = g_ScriptContext.actor->position.z;
        g_ScriptContext.effectPosition.z = actorZ + cosf(yaw) * F(0);
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    }
}

FORCE_INLINE void SetEffectRotation(Script *script)
{
    g_ScriptContext.effectRotation.x = F(0) * 0.017453292f;
    g_ScriptContext.effectRotation.y = F(1) * 0.017453292f;
    g_ScriptContext.effectRotation.z = F(2) * 0.017453292f;
}

FORCE_INLINE void SetEffectRotationByActor(Script *script, Vec3WA &zero)
{
    if (g_ScriptContext.actor) {
        float yaw = Actor_GetYaw(g_ScriptContext.actor);
        g_ScriptContext.effectRotation.x = F(0) * 0.017453292f;
        g_ScriptContext.effectRotation.y = F(1) * 0.017453292f + yaw;
        g_ScriptContext.effectRotation.z = F(2) * 0.017453292f;
    } else {
        SetZero(g_ScriptContext.effectRotation, zero);
    }
}

FORCE_INLINE void SetEffectRotationByObject(Script *script)
{
    if (g_ScriptContext.object) {
        // The game multiplies by 180/pi here; the degrees of the script would need the inverse.
        g_ScriptContext.effectRotation.x = g_ScriptContext.object->rotation.x + F(0) * 57.29578f;
        g_ScriptContext.effectRotation.y = g_ScriptContext.object->rotation.y + F(1) * 57.29578f;
        g_ScriptContext.effectRotation.z = g_ScriptContext.object->rotation.z + F(2) * 57.29578f;
    } else {
        ClearVector(g_ScriptContext.effectRotation);
    }
}

FORCE_INLINE void SpawnEffectFromPack(Script *script, int *&group, int *&pack, int *&number, int *pc)
{
    script->pc = Script_ReadOpOperands2(script, pc, &group, &pack);
    script->pc = Script_ReadOperand(script, script->pc, &number);
    SetResult(script, (Addr)SpawnEffect(*group << 24 | *pack << 12 | *number));
}

FORCE_INLINE void SpawnEffectWithRange(Script *script, int *&id, int *pc, int once)
{
    int *range = Script_ReadOpOperand(script, pc, &id);
    script->pc = range;
    SetResult(script, (Addr)Effect_CreateWithRange(*id, once, (Vec2 *)range));
    script->pc += 2;
}

FORCE_INLINE void SpawnEffectOnNamedActor(Script *script, int *&id, int *pc)
{
    script->pc = Script_ReadOpOperand(script, pc, &id);
    SetResult(script, 0);
    Actor *actor = (Actor *)Actor_FindByName((const char *)script->pc);
    if (actor) {
        EffectView *effect = CreateEffect(*id);
        if (effect) {
            Effect_ApplySpawnParams(effect);
            FollowActor(effect, *id, actor);
        }
        SetResult(script, (Addr)effect);
    }
    SkipString(script);
}

FORCE_INLINE void SpawnEffectOnActorOrPartner(Script *script, int *&id, int *&onPartner, int *pc)
{
    script->pc = Script_ReadOpOperands2(script, pc, &id, &onPartner);
    SetResult(script, 0);
    Actor *actor = 0;
    if (*onPartner) {
        if (g_ScriptContext.actor)
            actor = g_ScriptContext.actor->partner;
    } else {
        actor = g_ScriptContext.actor;
    }
    if (actor) {
        EffectView *effect = CreateEffect(*id);
        if (effect) {
            Effect_ApplySpawnParams(effect);
            FollowActor(effect, *id, actor);
        }
        SetResult(script, (Addr)effect);
    }
}

FORCE_INLINE void SpawnEffectOnObject(Script *script, int *&id, int *pc)
{
    script->pc = Script_ReadOpOperand(script, pc, &id);
    SetResult(script, 0);
    if (g_ScriptContext.object) {
        EffectView *effect = CreateEffect(*id);
        if (effect) {
            Effect_ApplySpawnParams(effect);
            SetUpdate(effect, (void *)FieldEffect_FollowObj, g_ScriptContext.object);
        }
        SetResult(script, (Addr)effect);
    }
}

FORCE_INLINE void SpawnEffectWithTimeScale(Script *script, int *&id, int *&timeScale, int *pc)
{
    script->pc = Script_ReadOpOperands2(script, pc, &id, &timeScale);
    EffectView *effect = CreateEffect(*id);
    if (effect) {
        Effect_ApplySpawnParams(effect);
        SetUpdate(effect, (void *)FieldEffect_UpdateTimeScale, timeScale);
    }
    SetResult(script, (Addr)effect);
}

FORCE_INLINE void SpawnEffectAtActor(Script *script, int *&id, int *pc)
{
    script->pc = Script_ReadOpOperand(script, pc, &id);
    SetResult(script, 0);
    if (g_ScriptContext.actor)
        SetResult(script, (Addr)SpawnEffect(*id));
}

FORCE_INLINE void DeleteEffect(Script *script, int *&id, int *pc)
{
    script->pc = Script_ReadOpOperand(script, pc, &id);
    if (g_ScriptContext.effectFlags & FIND_EFFECT_BY_KEY) {
        FieldEffect_DeleteByKey2(*id);
        g_ScriptContext.effectFlags &= ~FIND_EFFECT_BY_KEY;
    } else {
        FieldEffect_DeleteById(*id);
    }
}

FORCE_INLINE void SetEffectScale(Script *script, int *&id, float *&scale, int *pc)
{
    script->pc = Script_ReadOpOperands2(script, pc, &id, (int **)&scale);
    if (g_ScriptContext.effectFlags & FIND_EFFECT_BY_KEY) {
        FieldEffect_SetScaleByKey2(*id, *scale);
        g_ScriptContext.effectFlags &= ~FIND_EFFECT_BY_KEY;
    } else {
        FieldEffect_SetScaleById(*id, *scale);
    }
}

FORCE_INLINE void AttachEffectToActor(Script *script)
{
    int id = script->pc[1];
    int bone = script->pc[2];
    int mode = script->pc[3];
    SetResult(script, 0);
    if (g_ScriptContext.actor) {
        Effect *effect = (EffectView *)FieldEffect_Attach(g_ScriptContext.actor, id, bone, mode, -1.0f);
        if (effect)
            Effect_ApplySpawnParams(effect);
        SetResult(script, (Addr)effect);
    }
    script->pc += 4;
}

FORCE_INLINE void SetEffectPositionToNamedActor(Script *script)
{
    Actor *actor = (Actor *)Actor_FindByName((const char *)(script->pc + 1));
    int *p = script->pc;
    int len = strlen((const char *)(p + 1)) + 1;
    script->pc = AFTER_STRING(p, len, 1);
    if (actor) {
        g_ScriptContext.effectFlags &= ~(NEXT_EFFECT_POSITION | NEXT_EFFECT_MATRIX);
        SetPositionNear(script, actor->position);
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    }
    script->pc += 3;
}

FORCE_INLINE void SetEffectPlaceToNamedObject(Script *script, int *&id, int *pc)
{
    script->pc = Script_ReadOpOperand(script, pc, &id);
    FieldObj *fieldObj = FieldObj_FindByName((const char *)script->pc, *id);
    SkipString(script);
    if (fieldObj) {
        g_ScriptContext.effectFlags &= ~(NEXT_EFFECT_POSITION | NEXT_EFFECT_MATRIX);
        SetPositionNear(script, fieldObj->position);
        g_ScriptContext.effectRotation.x = fieldObj->rotation.x;
        g_ScriptContext.effectRotation.y = fieldObj->rotation.y;
        g_ScriptContext.effectRotation.z = fieldObj->rotation.z;
        g_ScriptContext.effectFlags |= NEXT_EFFECT_POSITION;
    }
}

FORCE_INLINE void RequestEffectEnd(Script *script, int *pc)
{
    EffectView *effect = FindEffect(pc[2]);
    if (effect)
        Effect_RequestEnd(effect);
    script->pc += 3;
}

FORCE_INLINE void PauseEffect(Script *script, int *pc)
{
    EffectView *effect = FindEffect(pc[2]);
    if (effect)
        effect->SetPaused(true);
    script->pc += 3;
}

FORCE_INLINE void ResumeEffect(Script *script, int *pc)
{
    EffectView *effect = FindEffect(pc[2]);
    if (effect)
        effect->flags &= ~EFFECT_PAUSED;
    script->pc += 3;
}

FORCE_INLINE void DeleteEffectByNumber(Script *script, int *pc)
{
    DeleteByIdOrKey(pc[1]);
    script->pc += 2;
}

FORCE_INLINE void ClearEffectTracks(Script *script, int *pc)
{
    EffectView *effect = FindEffect(pc[1]);
    if (effect)
        Effect_ClearTracksOf(effect);
    script->pc += 2;
}

FORCE_INLINE void DeleteFirstEffectOfActor(Script *script, int *pc)
{
    int *name = pc + 1;
    int len = strlen(script->str + 4) + 1;
    script->pc = AFTER_STRING(pc, len, 1);
    FieldEffect_DeleteFirstByActor((const char *)name, script->pc[0]);
    script->pc += 1;
}

// Operands and vectors stay in the case: as locals of the helpers they change the stack order.
int *ScriptOp_Effect(Script *script)
{
    int *a;
    int *b;
    int *c;
    float *scale;
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 2:
        EffectSystem_ResetEffects();
        script->pc += 1;
        break;
    case 3:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        EffectSystem_SetPaused((unsigned char)(*a != 0));
        break;
    case 4:
        SpawnEffectFromPack(script, a, b, c, pc);
        break;
    case 5:
        SpawnEffectWithRange(script, a, pc, 0);
        break;
    case 6:
        ScreenBreak_Start(0);
        script->pc += 1;
        break;
    case 7:
        SpawnEffectOnNamedActor(script, a, pc);
        break;
    case 8:
        SpawnEffectOnActorOrPartner(script, a, b, pc);
        break;
    case 9:
        SpawnEffectWithRange(script, a, pc, 1);
        break;
    case 10:
        ScreenBreak_FadeOut();
        script->pc += 1;
        break;
    case 11:
        SpawnEffectOnObject(script, a, pc);
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        if (*a)
            Effect_Delete((Effect *)AS_POINTER(*a));
        break;
    case 13:
        SpawnEffectWithTimeScale(script, a, b, pc);
        break;
    case 14:
        SpawnEffectAtActor(script, a, pc);
        break;
    case 15:
        DeleteEffect(script, a, pc);
        break;
    case 16:
        SetEffectScale(script, a, scale, pc);
        break;
    case 17:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        FieldEffect_SpawnWithAlpha(*a);
        break;
    case 18:
        AttachEffectToActor(script);
        break;
    case 100:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        g_ScriptContext.effectFlags &= ~(NEXT_EFFECT_POSITION | NEXT_EFFECT_MATRIX);
        switch (*a) {
        case 0:
            SetEffectPosition(script);
            break;
        case 1: {
            Vec3WA position;
            Vec3WA zero;
            SetEffectPositionByActor(script, position, zero);
            break;
        }
        case 2: {
            Vec3WA zero;
            SetEffectPositionByObject(script, zero);
            break;
        }
        case 3: {
            MatrixRows bone;
            Vec3WA zero;
            SetEffectPositionToActorBone(b, bone, zero);
            break;
        }
        case 4: {
            Vec3WA top;
            Vec3WA bottom;
            Vec3WA hit;
            Vec3WA zero;
            SetEffectPositionOnFloor(script, top, bottom, hit, zero);
            break;
        }
        case 5: {
            Vec4A position;
            Vec4A scale;
            SetEffectMatrixToActorBone(b, position, scale);
            break;
        }
        case 6: {
            Vec3WA position;
            SetEffectPositionByPartner(script, position);
            break;
        }
        case 7: {
            MatrixRows bone;
            Vec3WA zero;
            SetEffectPositionToPartnerBone(b, bone, zero);
            break;
        }
        case 8:
            ResetEffectMatrix(script);
            break;
        case 9: {
            MatrixRows bone;
            SetEffectMatrixByActorBone(b, bone);
            break;
        }
        case 10: {
            MatrixRows bone;
            SetEffectMatrixByPartnerBone(b, bone);
            break;
        }
        case 11:
            SetEffectPositionByTarget(script);
            break;
        case 12: {
            Vec3WA direction;
            Vec3WA delta;
            Vec3WA offset;
            SetEffectPositionTowardTarget(script, direction, delta, offset);
            break;
        }
        }
        script->pc += 3;
        break;
    case 101:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        switch (*a) {
        case 0:
            SetEffectRotation(script);
            break;
        case 1: {
            Vec3WA zero;
            SetEffectRotationByActor(script, zero);
            break;
        }
        case 2:
            SetEffectRotationByObject(script);
            break;
        }
        script->pc += 3;
        break;
    case 102:
        SetEffectPositionToNamedActor(script);
        break;
    case 103:
        SetEffectPlaceToNamedObject(script, a, pc);
        break;
    case 104:
        RequestEffectEnd(script, pc);
        break;
    case 105: {
        EffectView *effect;
        int id = pc[2];
        if (g_ScriptContext.effectFlags & FIND_EFFECT_BY_KEY)
            effect = (EffectView *)FieldEffect_FindByKey2(id);
        else
            effect = (EffectView *)FieldEffect_FindById(id);
        if (effect)
            return 0;
        g_ScriptContext.effectFlags &= ~FIND_EFFECT_BY_KEY;
        script->pc += 3;
        break;
    }
    case 106:
        g_ScriptContext.effectOptions |= script->pc[1];
        g_ScriptContext.effectFlags |= NEXT_EFFECT_OPTIONS;
        script->pc += 2;
        break;
    case 107:
        PauseEffect(script, pc);
        break;
    case 108:
        ResumeEffect(script, pc);
        break;
    case 109:
        DeleteEffectByNumber(script, pc);
        break;
    case 110:
        ClearEffectTracks(script, pc);
        break;
    case 111:
        DeleteFirstEffectOfActor(script, pc);
        break;
    case 112:
        g_ScriptContext.effectFlags |= NEXT_EFFECT_KEY;
        g_ScriptContext.effectKey = script->pc[1];
        script->pc += 2;
        break;
    case 113:
        g_ScriptContext.effectFlags |= FIND_EFFECT_BY_KEY;
        script->pc += 1;
        break;
    case 114:
        g_ScriptContext.effectFlags |= NEXT_EFFECT_TIME;
        g_ScriptContext.effectTime = (int)F(1);
        script->pc += 2;
        break;
    case 115:
        g_ScriptContext.effectOptions |= 1;
        g_ScriptContext.effectFlags |= NEXT_EFFECT_OPTIONS;
        script->pc += 1;
        break;
    }
    return script->pc;
}

#include "game/addr.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_id_funcs.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_scene.h"
#include "game/field_trap_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/model_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vec.h"
#include "game/game_camera.h"
#include "game/battle_param.h"
#include "game/actor_flags.h"
#include "game/sound.h"

void FieldTrap_ShowBlast(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x1001001, 1);
    unsigned char single;
    if (effect) {
        float matrix[16];
        Vec3 pos, scale;
        Model_GetWorldMatrixById(&actor->model, 0, matrix);
        pos.x = matrix[12];
        pos.z = matrix[14];
        pos.y = matrix[13] + 1.5f;
        scale.x = 1.5f;
        scale.y = 1.5f;
        scale.z = 1.5f;
        effect->position = pos;
        effect->scale = scale;
    }
    GameCamera_StartShakeEx(
        (GameCamera *)g_Camera, CAMERA_SHAKE_RANDOM_NO_RETURN, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x4E, single = 0, 0, FULL_VOLUME, CENTER_PAN);
}

bool FieldTrap_IsPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & BATTLE_POISON_TRAP_ON) != 0;
    }
    return false;
}

void FieldTrap_SetPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= BATTLE_POISON_TRAP_ON;
    }
}

void FieldTrap_ClearPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~BATTLE_POISON_TRAP_ON;
    }
}

bool FieldTrap_IsStunOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & BATTLE_STUN_TRAP_ON) != 0;
    }
    return false;
}

void FieldTrap_SetStunOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= BATTLE_STUN_TRAP_ON;
    }
}

void FieldTrap_ClearStunOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~BATTLE_STUN_TRAP_ON;
    }
}

bool FieldTrap_IsZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & BATTLE_ZONE_TRAP_ON) != 0;
    }
    return false;
}

void FieldTrap_SetZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= BATTLE_ZONE_TRAP_ON;
    }
}

void FieldTrap_ClearZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~BATTLE_ZONE_TRAP_ON;
    }
}

void FieldTrap_SpawnStun(Actor *actor)
{
    FieldObj *fieldObj;
    fieldObj = 0;
    if (!(actor->options & 0x8000)) {
        Vec3WA position = actor->position;
        Vec3WA scale;
        Vec3WA rotation;
        int slot, kind;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        if (CharaId_GetBase(actor->id) == 0x61) {
            if (FieldObj_FindScriptEntry(-1, "STAN_B", &slot, &kind))
                fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
        } else {
            if (FieldObj_FindScriptEntry(-1, "STAN_S", &slot, &kind))
                fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
        }
        if (fieldObj)
            fieldObj->actor = actor;
    }
}

void FieldTrap_SpawnPoison(Actor *actor)
{
    Vec3WA position = actor->position;
    Vec3WA scale;
    Vec3WA rotation;
    int slot, kind;
    FieldObj *fieldObj;
    fieldObj = 0;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, "POISON", &slot, &kind))
        fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
    if (fieldObj)
        fieldObj->actor = actor;
}

void FieldTrap_SpawnStunTrap(Actor *actor)
{
    FieldObj *fieldObj;
    fieldObj = 0;
    if (!(actor->options & 0x8000)) {
        Vec3WA position = actor->position;
        Vec3WA scale;
        Vec3WA rotation;
        int slot, kind;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        if (FieldObj_FindScriptEntry(-1, "STAN_TRAP", &slot, &kind))
            fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
        if (fieldObj)
            fieldObj->actor = actor;
    }
}

static inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, FULL_VOLUME, CENTER_PAN);
}

void FieldTrap_ShowHit(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x1007000, 1);
    if (effect) {
        Mat44A matrix;
        Vec3 vec;
        Model_GetWorldMatrixById(&actor->model, 0, &matrix);
        vec.x = matrix.m[3][0];
        vec.y = matrix.m[3][1];
        vec.z = matrix.m[3][2];
        vec.y += 0.75f;
        effect->position = vec;
        vec.x = 0.0f;
        vec.y = (actor->flags & ACTOR_IS_MASTER) ? Actor_GetYaw(actor->partner) : Actor_GetYaw(actor);
        vec.z = 0.0f;
        effect->rotation = vec;
    }
    GameCamera_StartShakeEx(
        (GameCamera *)((Addr)g_Camera), CAMERA_SHAKE_RANDOM_NO_RETURN, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f);
    Se(0x5E, false);
}

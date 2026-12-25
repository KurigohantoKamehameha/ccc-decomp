#include "game/actor.h"
#include "game/field_obj.h"
#include "game/camera_globals.h"
#include "game/chara_id_funcs.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_scene.h"
#include "game/field_trap_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/model_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vec.h"

extern "C" {
extern char D_08A211A4[];
extern char D_08A211AC[];
extern char D_08A211B4[];
extern char D_08A211BC[];
}

void FieldTrap_ShowBlast(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x1001001, 1);
    unsigned char single;
    if (effect) {
        float matrix[16];
        Vec3 pos, scale;
        Model_GetWorldMatrixById((Model *)(((char *)actor) + 0x3F0), 0, matrix);
        pos.x = matrix[12];
        pos.z = matrix[14];
        pos.y = matrix[13] + 1.5f;
        scale.x = 1.5f;
        scale.y = 1.5f;
        scale.z = 1.5f;
        effect->position = pos;
        effect->scale = scale;
    }
    GameCamera_StartShakeEx((GameCamera *)g_Camera, 4, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x4E, single = 0, 0, 0x7F, 0x40);
}

bool FieldTrap_IsPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & 0x40000) != 0;
    }
    return false;
}

void FieldTrap_SetPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= 0x40000;
    }
}

void FieldTrap_ClearPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~0x40000;
    }
}

bool FieldTrap_IsStanOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & 0x80000) != 0;
    }
    return false;
}

void FieldTrap_SetStanOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= 0x80000;
    }
}

void FieldTrap_ClearStanOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~0x80000;
    }
}

bool FieldTrap_IsZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & 0x100000) != 0;
    }
    return false;
}

void FieldTrap_SetZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= 0x100000;
    }
}

void FieldTrap_ClearZoneOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~0x100000;
    }
}

void FieldTrap_SpawnStan(Actor *actor)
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
            if (FieldObj_FindScriptEntry(-1, D_08A211A4, &slot, &kind))
                fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
        } else {
            if (FieldObj_FindScriptEntry(-1, D_08A211AC, &slot, &kind))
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
    if (FieldObj_FindScriptEntry(-1, D_08A211B4, &slot, &kind))
        fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
    if (fieldObj)
        fieldObj->actor = actor;
}

void FieldTrap_SpawnStanTrap(Actor *actor)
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
        if (FieldObj_FindScriptEntry(-1, D_08A211BC, &slot, &kind))
            fieldObj = FieldObj_New(g_FieldObjLists[1], slot, kind, &position, &scale, &rotation, 0, 0);
        if (fieldObj)
            fieldObj->actor = actor;
    }
}

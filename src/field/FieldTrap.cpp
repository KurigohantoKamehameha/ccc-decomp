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
    Effect *t = EffectSystem_Create(0x1001001, 1);
    unsigned char z;
    if (t) {
        float m[16];
        Vec3 p, s;
        Model_GetWorldMatrixById((Model *)(((char *)actor) + 0x3F0), 0, m);
        p.x = m[12];
        p.z = m[14];
        p.y = m[13] + 1.5f;
        s.x = 1.5f;
        s.y = 1.5f;
        s.z = 1.5f;
        t->position = p;
        t->scale = s;
    }
    GameCamera_StartShakeEx((GameCamera *)g_Camera, 4, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x4E, z = 0, 0, 0x7F, 0x40);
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

typedef struct O {
    char p[0x1B8];
    void *owner;
} O;

typedef struct Actor {
    char p[0x14];
    int chara;
    char p18[0x3C - 0x18];
    unsigned int flags;
    char q[0xA20 - 0x40];
    Vec3W pos;
} Actor;

void FieldTrap_SpawnStan(Actor *actor)
{
    O *o;
    o = 0;
    if (!(actor->flags & 0x8000)) {
        Vec3W pos = actor->pos;
        Vec4 scale;
        Vec4 rot;
        int a, b;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (CharaId_GetBase(actor->chara) == 0x61) {
            if (FieldObj_FindScriptEntry(-1, D_08A211A4, &a, &b))
                o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        } else {
            if (FieldObj_FindScriptEntry(-1, D_08A211AC, &a, &b))
                o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        }
        if (o)
            o->owner = actor;
    }
}

typedef struct X {
    char p[0xA20];
    Vec3W pos;
} X;

void FieldTrap_SpawnPoison(Actor *actor)
{
    Vec3W pos = ((X *)actor)->pos;
    Vec4 scale;
    Vec4 rot;
    int a, b;
    O *o;
    o = 0;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, D_08A211B4, &a, &b))
        o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
    if (o)
        o->owner = (X *)actor;
}

typedef struct SpawnStanTrapX {
    char p[0x3C];
    unsigned int flags;
    char q[0xA20 - 0x40];
    Vec3W pos;
} SpawnStanTrapX;

void FieldTrap_SpawnStanTrap(Actor *actor)
{
    O *o;
    o = 0;
    if (!(((SpawnStanTrapX *)actor)->flags & 0x8000)) {
        Vec3W pos = ((SpawnStanTrapX *)actor)->pos;
        Vec4 scale;
        Vec4 rot;
        int a, b;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (FieldObj_FindScriptEntry(-1, D_08A211BC, &a, &b))
            o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        if (o)
            o->owner = (SpawnStanTrapX *)actor;
    }
}

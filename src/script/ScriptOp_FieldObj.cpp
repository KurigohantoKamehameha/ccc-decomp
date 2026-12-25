#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/effect.h"
#include "game/field_model.h"
#include "game/model_ops.h"
#include "game/treasure.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/script_state.h"
#include "game/game_camera.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/palette_anim_funcs.h"
#include "game/flag_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/model_funcs.h"
#include "game/field_model_funcs.h"
#include "game/vec3_funcs.h"
#include "game/design_data_funcs.h"
#include "game/box_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/trail_task_funcs.h"
#include "game/mem_funcs.h"
#include "game/libc_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/treasure_funcs.h"
#include "game/script_op_funcs.h"
#include "game/motion_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/angle_funcs.h"
#include "game/camera_globals.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/script_context_globals.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"

using namespace vec_ops;

inline Vec4A Dir(const Vec4A &v)
{
    Vec4A r;
    Vfpu_Vec4Normalize3(&r, &v);
    r.w = 0.0f;
    return r;
}

inline Vec4A Scaled(const Vec4A &v, float f)
{
    Vec4A r;
    Vfpu_Vec4Scale(&r, &v, f);
    return r;
}

inline void SetPos(Model *model, const Vec3WA *pos)
{
    if (pos) {
        model->position.x = pos->x;
        model->position.y = pos->y;
        model->position.z = pos->z;
    }
}

inline void SetRot(Model *model, const float *rot)
{
    model->rotation.x = rot[0];
    model->rotation.y = rot[1];
    model->rotation.z = rot[2];
}

inline void SetAlpha(Model *model, float a)
{
    model->flags |= 0x40;
    model->alpha = (int)(a * 255.0f);
}

struct Deletable {
    char p[0x44];
    virtual ~Deletable();
};

#define F(k) (((float *)script->pc)[k])

FORCE_INLINE void AimAtOwnersTarget(float *&fa, float *&fb)
{
    if (g_ScriptContext.object->actor->nearestTarget) {
        Actor_GetPos((Actor *)g_ScriptContext.object->actor->nearestTarget, &g_ScriptContext.object->moveTarget);
        g_ScriptContext.object->moveTarget.y += *fb;
    } else {
        float ang = Actor_GetYaw(g_ScriptContext.object->actor);
        g_ScriptContext.object->moveTarget.x = g_ScriptContext.object->position.x + sinf(ang) * *fa;
        g_ScriptContext.object->moveTarget.y = g_ScriptContext.object->position.y + *fb;
        g_ScriptContext.object->moveTarget.z = g_ScriptContext.object->position.z + cosf(ang) * *fa;
    }
}

FORCE_INLINE void AimAtOwner(float *&fb)
{
    Actor_GetPos(g_ScriptContext.object->actor, &g_ScriptContext.object->moveTarget);
    g_ScriptContext.object->moveTarget.y += *fb;
}

FORCE_INLINE void AimAhead(float *&fa, float *&fb)
{
    g_ScriptContext.object->moveTarget.x =
        g_ScriptContext.object->position.x + sinf(g_ScriptContext.object->rotation.y) * *fa;
    g_ScriptContext.object->moveTarget.y = g_ScriptContext.object->position.y + *fb;
    g_ScriptContext.object->moveTarget.z =
        g_ScriptContext.object->position.z + cosf(g_ScriptContext.object->rotation.y) * *fa;
}

FORCE_INLINE void AimAtFoundActor(float *&fa, float *&fb)
{
    Actor *actor = 0;
    if (g_ScriptContext.object->flags & 0x400)
        actor = Actor_FindByKind(0);
    else if (g_ScriptContext.object->flags & 0x800)
        actor = Actor_FindByKind(2);
    if (actor) {
        g_ScriptContext.object->moveTarget = actor->position;
        g_ScriptContext.object->moveTarget.x = g_ScriptContext.object->moveTarget.x + *fa;
        g_ScriptContext.object->moveTarget.y = g_ScriptContext.object->moveTarget.y + *fb;
    } else {
        g_ScriptContext.object->moveTarget.x = 0.0f;
        g_ScriptContext.object->moveTarget.y = 0.0f;
        g_ScriptContext.object->moveTarget.z = 0.0f;
    }
}

FORCE_INLINE void SpawnByName(
    Script *script, int *&a, int *&b, Vec3WA &pos, Vec3WA &scale, Vec3WA &rot, int &au0, int &au1)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    float *p = (float *)script->pc;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    pos.x = p[0];
    pos.y = p[1];
    pos.z = p[2];
    rot.x = p[3] * 0.017453292f;
    rot.y = p[4] * 0.017453292f;
    rot.z = p[5] * 0.017453292f;
    FieldObj *fieldObj = 0;
    Vec3WA *ps = &scale;
    if (FieldObj_FindScriptEntry(-1, (const char *)(p + 6), &au0, &au1)) {
        fieldObj = FieldObj_New(g_FieldObjLists[*a], au0, au1, &pos, ps, &rot, 0, 0);
        strcpy(fieldObj->name, (char *)script->pc + 0x18);
    } else if (BgField_GetDesign()) {
        int i;
        int n = DesignData_GetModelCount((DesignData *)BgField_GetDesign());
        for (i = 0; i < n; i++) {
            if (strstr(
                    (const char *)DesignData_GetModel((DesignData *)BgField_GetDesign(), i), (char *)script->pc + 0x18))
                break;
        }
        if (i != n) {
            DungeonMap *map = (DungeonMap *)BgField_GetMap();
            if (map && map->models) {
                fieldObj = FieldObj_New(g_FieldObjLists[*a], 0, 0, &pos, ps, &rot, 0,
                    FieldModel_AcquireInstance((FieldModel *)map->models[i]));
                BgField_LoadCurrentFld((int)fieldObj, i);
                strcpy(fieldObj->name, (char *)script->pc + 0x18);
                FieldObj_IsBarrier(fieldObj);
            }
        }
    }
    if (fieldObj)
        fieldObj->markerId = *b;
    script->res2 = script->res = (int)fieldObj;
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((char *)script->pc + 0x18) + 1, 6);
}

FORCE_INLINE void SetDrawDistance(Script *script, int *&a, float *&fa)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, (int **)&fa);
    FieldObj *fieldObj = (FieldObj *)*a;
    if (fieldObj)
        fieldObj->drawDistance = *fa;
}

FORCE_INLINE void SpawnProp(Script *script, int *&a, int *&b, Vec3WA &pos, Vec3WA &scale, Vec3WA &rot, int &u0, int &u1)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    float *p = (float *)script->pc;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    FieldObj *fieldObj = 0;
    pos.x = p[0];
    pos.y = p[1];
    pos.z = p[2];
    Vec3WA *ps = &scale;
    rot.x = p[3] * 0.017453292f;
    rot.y = p[4] * 0.017453292f;
    rot.z = p[5] * 0.017453292f;
    u1 = 0;
    u0 = 0;
    FieldModel *model = (FieldModel *)FieldAsset_GetProp(*b);
    if (model) {
        FieldObj_FindScriptEntry(-1, model->name, &u0, &u1);
        fieldObj = FieldObj_New(g_FieldObjLists[*a], u0, u1, &pos, ps, &rot, 0, FieldModel_AcquireInstance(model));
        if (fieldObj)
            strcpy(fieldObj->name, model->name);
    }
    script->res2 = script->res = (int)fieldObj;
    script->pc += 6;
}

FORCE_INLINE void SetObjectFlags(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    FieldObj *fieldObj = (FieldObj *)*a;
    if (fieldObj)
        fieldObj->flags |= *b;
}

FORCE_INLINE void SetObjectId(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    FieldObj *fieldObj = (FieldObj *)*a;
    if (fieldObj)
        fieldObj->id = *b;
}

FORCE_INLINE void LoadModel(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int r = (int)FieldModel_New((char *)script->pc, *a, (short)*b, 0, 1.0f);
    script->res2 = script->res = r;
    SkipString(script);
}

FORCE_INLINE void AcquireModelInstance(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int r =
        (int)FieldModel_AcquireInstance(((FieldModel **)g_FieldObjScripts[g_ScriptContext.object->scriptId].vars)[*a]);
    script->res = r;
    script->res2 = r;
}

FORCE_INLINE void ShowModel(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Model *model = (Model *)*a;
    SetPos(model, &g_ScriptContext.object->position);
    SetRot(model, &g_ScriptContext.object->rotation.x);
    Model_SetScale(model, g_ScriptContext.object->scale.x * 0.1f);
    SetAlpha(model, g_ScriptContext.object->alpha);
    if (g_ScriptContext.object->vars)
        *g_ScriptContext.object->vars = model;
    g_ScriptContext.object->originalColor = model->color;
}

FORCE_INLINE void SetShape(Script *script)
{
    int off = script->pc[1];
    g_ScriptContext.object->shape = (script->base + off);
    script->pc += 2;
}

FORCE_INLINE void UpdateModel(Script *script, int *&a, Mat4A &matrix)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Model *model = (Model *)*a;
    Model_UpdateAnims(model);
    Model_UpdateTweens(model);
    if (g_ScriptContext.object->flags & 0x2000) {
        Mat4A *dst = ((Mat4A *)&model->matrix);
        Mat4A *cam = (Mat4A *)GameCamera_GetInverseRotation(g_Camera);
        Model_BuildMatrix(model);
        Vfpu_Mat4Mul(dst, dst, cam);
    } else if (g_ScriptContext.object->flags & 0x4000) {
        Mat4A *dst = ((Mat4A *)&model->matrix);
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotY(&matrix, &matrix, -GameCamera_GetYaw(g_Camera));
        Model_BuildMatrix(model);
        Vfpu_Mat4Mul(dst, dst, &matrix);
    }
}

FORCE_INLINE void SpawnEffectAtOffset(Script *script, int *&a, int *&b, int *&c, Vec3 &v)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    Effect *effect = (Effect *)EffectSystem_Create(*a << 24 | *b << 12 | *c, 1);
    if (effect) {
        v.x = g_ScriptContext.object->position.x + F(0);
        v.y = g_ScriptContext.object->position.y + F(1);
        v.z = g_ScriptContext.object->position.z + F(2);
        effect->position = v;
    }
    script->res2 = script->res = (int)effect;
    script->pc += 3;
}

FORCE_INLINE void IsSilentTreasureTaken(Script *script)
{
    script->res2 = script->res = 0;
    AreaShape *area = AreaShape_FindByFieldObj(g_ScriptContext.object);
    if (area) {
        TreasureEntry *table = Treasure_GetTable();
        if (table) {
            TreasureEntry *entry = table + (area->shape->id >> 16);
            if (entry->silent) {
                int r = Flag_GetRareTreasure(entry->flagId);
                script->res = r;
                script->res2 = r;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SpawnFromActor(Script *script, int *&a, Vec3WA &pos, Vec3WA &scale, Vec3WA &rot)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    if (g_ScriptContext.actor) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Vec3WA *ps = &scale;
        pos.x = g_ScriptContext.effectPosition.x;
        pos.y = g_ScriptContext.effectPosition.y;
        pos.z = g_ScriptContext.effectPosition.z;
        rot.x = g_ScriptContext.effectRotation.x;
        rot.y = g_ScriptContext.effectRotation.y;
        rot.z = g_ScriptContext.effectRotation.z;
        FieldObj *fieldObj = FieldObj_New(g_FieldObjLists[g_ScriptContext.actor->group],
            g_ScriptContext.actor->scriptSlot + 10, *a, &pos, ps, &rot, 0, 0);
        if (fieldObj) {
            fieldObj->actor = g_ScriptContext.actor;
            fieldObj->flags |= 0x20000000;
        }
        script->res2 = script->res = (int)fieldObj;
    } else {
        script->res2 = script->res = 0;
    }
}

FORCE_INLINE void SetMoveTarget(Script *script, int *&a, float *&fa, float *&fb)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fa, (int **)&fb);
    script->pc = Script_ReadOperand(script, script->pc, &a);
    switch (*a) {
    case 1:
        AimAtOwner(fb);
        return;
    case 0:
        AimAtOwnersTarget(fa, fb);
        return;
    case 2:
        AimAhead(fa, fb);
        return;
    case 3:
        AimAtFoundActor(fa, fb);
        return;
    }
}

FORCE_INLINE void StartTrail(Script *script, int *&a, int *&b, float *&fc)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, (int **)&fc);
    void *r = 0;
    void *m = Mem_New(0x280);
    if (m) {
        TrailTask_Ctor(m, &g_ScriptContext.object->position, *a, *b, *fc);
        r = m;
    }
    script->res2 = script->res = (int)r;
}

FORCE_INLINE void DeleteTask(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Deletable *deletable = (Deletable *)*a;
    delete deletable;
}

FORCE_INLINE void HasReachedTarget(Script *script, Vec3WA &d0, Vec3WA &d1, float *&fa)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fa);
    Sub(d0, g_ScriptContext.object->moveTarget, g_ScriptContext.object->position);
    d1 = d0;
    float d = Vfpu_Sqrtf(d1.x * d1.x + d1.y * d1.y + d1.z * d1.z);
    script->res2 = (d <= *fa) ? (script->res = 1) : (script->res = 0);
}

FORCE_INLINE void NewModelInstance(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int r = (int)FieldModel_NewInstance((int **)(void *)FieldAsset_GetModel(*a));
    script->res2 = script->res = r;
}

FORCE_INLINE void SetPaletteAnim(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    void *e = (void *)FieldAsset_GetModel(*a);
    int *p = script->pc;
    FieldModel_SetPaletteAnim((FieldModel *)e, p[0], p[1], p[2], p[3], p[4], ((float *)p)[5]);
    script->pc += 6;
}

FORCE_INLINE void SetRadius(Script *script, float *&f)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&f);
    FieldObj_SetRadiusByName((char *)script->pc, *f);
    SkipString(script);
}

FORCE_INLINE void AddCollision(Script *script, int *&a, Mat4A &matrix, Vec4A &t)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, g_ScriptContext.object->rotation.y);
    t.x = g_ScriptContext.object->position.x;
    t.y = g_ScriptContext.object->position.y;
    t.z = g_ScriptContext.object->position.z;
    t.w = 1.0f;
    Vfpu_Mat4Translate(&matrix, &matrix, &t);
    BgField_GetCollisionList();
    g_ScriptContext.object->collisionData = (void *)FieldAsset_GetCollision(*a);
    g_ScriptContext.object->collision =
        (Collision *)FieldAsset_AddCollision((int)g_ScriptContext.object->collisionData, 0, &matrix);
    script->res2 = script->res = (int)g_ScriptContext.object->collision;
}

FORCE_INLINE void FadeIn(Script *script)
{
    g_ScriptContext.object->alpha = g_ScriptContext.object->alpha + ((float *)script->pc)[1];
    if (g_ScriptContext.object->alpha < 0.0f)
        g_ScriptContext.object->alpha = 0.0f;
    else if (g_ScriptContext.object->alpha > 1.0f)
        g_ScriptContext.object->alpha = 1.0f;
    script->pc += 2;
}

FORCE_INLINE void FollowTargetActor(Script *script, int *&a)
{
    void *actor;
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int o = *a;
    if (g_ScriptContext.object->flags & 0x400)
        actor = Actor_FindByKind(0);
    else
        actor = Actor_FindByKind(2);
    g_ScriptContext.object->position = ((Actor *)actor)->position;
    SetPos((Model *)o, &g_ScriptContext.object->position);
}

FORCE_INLINE void IsTreasureTaken(Script *script)
{
    script->res2 = script->res = 0;
    AreaShape *area = AreaShape_FindByFieldObj(g_ScriptContext.object);
    int rare = FieldObj_IsRareTreasure(g_ScriptContext.object);
    if (area) {
        TreasureEntry *table = Treasure_GetTable();
        if (table) {
            TreasureEntry *entry = table + (area->shape->id >> 16);
            if (entry->silent == 0) {
                if (rare)
                    script->res2 = script->res = Flag_GetRareTreasure(entry->flagId);
                else
                    script->res2 = script->res = Flag_GetTreasure(entry->flagId);
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SetDisabled(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    FieldObj_SetDisabled((char *)script->pc, *a, *b);
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_UpdatePartCollisions((int)bgField);
    SkipString(script);
}

FORCE_INLINE void TestFlags(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, *a);
    script->res2 = script->res = 0;
    if (fieldObj && (fieldObj->flags & *b)) {
        script->res = 1;
        script->res2 = 1;
    }
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((const char *)script->pc) + 1, 0);
}

FORCE_INLINE void IsModelLoaded(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    void *e = (void *)FieldAsset_GetModel(*a);
    script->res2 = e ? (script->res = 1) : (script->res = 0);
}

FORCE_INLINE void SetScriptModel(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    ((void **)g_FieldObjScripts[g_ScriptContext.object->scriptId].vars)[*a] = (void *)*b;
    int v = *b;
    script->res = v;
    script->res2 = v;
}

FORCE_INLINE void SpawnEffectHere(Script *script, Vec3 &p, Vec3 &r)
{
    int id = script->pc[2];
    FieldObj *fieldObj = g_ScriptContext.object;
    if (fieldObj) {
        Effect *effect =
            (Effect *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)((void (*)())FieldEffect_Add));
        if (effect) {
            p.x = fieldObj->position.x;
            p.y = fieldObj->position.y;
            p.z = fieldObj->position.z;
            r.x = fieldObj->rotation.x;
            r.y = fieldObj->rotation.y;
            r.z = fieldObj->rotation.z;
            effect->position = p;
            effect->rotation = r;
        }
    }
    script->pc += 3;
}

FORCE_INLINE void SetMotionPlaying(Script *script)
{
    int id = script->pc[1];
    int on = script->pc[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, id);
    if (fieldObj && fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (model) {
            if (on)
                SetMotionPaused(model, false);
            else
                SetMotionPaused(model, true);
        }
    }
    SkipString(script);
}

FORCE_INLINE void SetMotionFrame(Script *script)
{
    int id = script->pc[1];
    float v = ((float *)script->pc)[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, id);
    if (fieldObj && fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (model) {
            if (!(v < Motion_GetLength((Motion *)model->motion)))
                v = Motion_GetLength((Motion *)model->motion);
            model->frame = v;
            SetMotionPaused(model, false);
            Model_UpdateAnims(model);
            SetMotionPaused(model, true);
        }
    }
    SkipString(script);
}

FORCE_INLINE void SetDrawn(Script *script)
{
    int id = script->pc[1];
    int on = script->pc[2];
    FieldObj *fieldObj = FieldObj_FindByName((char *)(script->pc + 3), id);
    if (fieldObj) {
        if (on)
            fieldObj->drawFlags &= ~1;
        else
            fieldObj->drawFlags |= 1;
    }
    script->pc += 3;
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((char *)script->pc) + 1, 0);
}

FORCE_INLINE void StartFadeByName(Script *script)
{
    int id = script->pc[1];
    int n1 = script->pc[2];
    float v1 = ((float *)script->pc)[3];
    float v2 = ((float *)script->pc)[4];
    int *name = script->pc + 5;
    FieldObj *fieldObj = FieldObj_FindByName((char *)name, id);
    if (fieldObj) {
        fieldObj->fadeFrame = 0;
        fieldObj->fadeFrames = n1;
        fieldObj->alpha = v1;
        fieldObj->alphaFrom = v1;
        fieldObj->alphaTo = v2;
        if (fieldObj->drawFlags & 4)
            fieldObj->drawFlags &= ~4;
        if (v2 == 0.0f)
            fieldObj->drawFlags |= 8;
        else
            fieldObj->drawFlags &= ~8;
    }
    script->pc += 5;
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((const char *)name) + 1, 0);
}

FORCE_INLINE void SetSecondName(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    char *q = (char *)script->pc;
    char *o = (char *)*a;
    if (o) {
        unsigned int n = strlen((const char *)q);
        if (n >= 0x20)
            n = 0x1F;
        memcpy(((FieldObj *)o)->name2, q, n);
    }
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((const char *)q) + 1, 0);
}

FORCE_INLINE void AttachToActor(Script *script)
{
    const char *name = (const char *)(script->pc + 1);
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen(name) + 1, 0);
    int *q = script->pc;
    int x = q[1];
    int y = q[2];
    int z = q[3];
    script->pc += 4;
    FieldObj_AttachToActor(name, x, y, z);
}

FORCE_INLINE void DetachFromActor(Script *script)
{
    const char *name = (const char *)(script->pc + 1);
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen(name) + 1, 0);
    int *q = script->pc;
    int x = q[1];
    script->pc += 2;
    FieldObj_DetachFromActor(name, x);
}

FORCE_INLINE void StartFade(Script *script)
{
    FieldObj *fieldObj = g_ScriptContext.object;
    float v1 = ((float *)script->pc)[1];
    float v2 = ((float *)script->pc)[2];
    float v3 = ((float *)script->pc)[3];
    if (fieldObj) {
        fieldObj->fadeFrame = 0;
        fieldObj->fadeFrames = (int)v3;
        fieldObj->alpha = v1;
        fieldObj->alphaFrom = v1;
        fieldObj->alphaTo = v2;
        if (fieldObj->drawFlags & 4)
            fieldObj->drawFlags &= ~4;
        if (v2 == 0.0f)
            fieldObj->drawFlags |= 8;
        else
            fieldObj->drawFlags &= ~8;
    }
    script->pc += 4;
}

FORCE_INLINE void SpawnEffectAtObject(Script *script, Vec3 &p, Vec3 &r)
{
    int id = script->pc[2];
    FieldObj *fieldObj = FieldObj_FindById(script->pc[1]);
    if (fieldObj) {
        Effect *effect =
            (Effect *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)((void (*)())FieldEffect_Add));
        if (effect) {
            p.x = fieldObj->position.x;
            p.y = fieldObj->position.y;
            p.z = fieldObj->position.z;
            r.x = fieldObj->rotation.x;
            r.y = fieldObj->rotation.y;
            r.z = fieldObj->rotation.z;
            effect->position = p;
            effect->rotation = r;
        }
    }
    script->pc += 3;
}

int *ScriptOp_FieldObj(Script *script)
{
    int *a;
    int *b;
    int *c;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
    case 1:
        break;
    case 2: {
        Vec3WA pos;
        Vec3WA scale;
        Vec3WA rot;
        int au0;
        int au1;
        SpawnByName(script, a, b, pos, scale, rot, au0, au1);
        break;
    }
    case 4: {
        float *fa;
        SetDrawDistance(script, a, fa);
        break;
    }
    case 5: {
        Vec3WA pos;
        Vec3WA scale;
        Vec3WA rot;
        int u0;
        int u1;
        SpawnProp(script, a, b, pos, scale, rot, u0, u1);
        break;
    }
    case 6:
        SetObjectFlags(script, a, b);
        break;
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldObj_SetFlagsByName((char *)script->pc, *a);
        SkipString(script);
        break;
    case 8:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldObj_ClearFlagsByName((char *)script->pc, *a);
        SkipString(script);
        break;
    case 9:
        SetObjectId(script, a, b);
        break;
    case 10:
        LoadModel(script, a, b);
        break;
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldModel_Delete(((FieldModel **)g_FieldObjScripts[g_ScriptContext.object->scriptId].vars)[*a]);
        break;
    case 12:
        AcquireModelInstance(script, a);
        break;
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldModel_ReleaseInstance(
            ((FieldModel **)g_FieldObjScripts[g_ScriptContext.object->scriptId].vars)[*a], (Model *)*b);
        break;
    case 14:
        ShowModel(script, a);
        break;
    case 15: {
        Vec3WA cameraPos;
        Vec3 v0;
        Vec3 av1;
        Vec4A tt;
        Mat4A matrix;
        float d;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        void *actor = Actor_FindByKind(g_Camera->actorKind);
        Model *model = (Model *)*a;
        if (actor) {
            Actor_GetPos((Actor *)actor, &cameraPos);
        } else {
            Vec3WA q;
            Vec3WA *pq = &q;
            q.x = g_Camera->target.x;
            q.y = g_Camera->target.y;
            q.z = g_Camera->target.z;
            cameraPos = q;
        }
        if (model) {
            Model_GetBoneWorldMatrix(model, 0, &matrix);
            tt.x = matrix.m[12];
            tt.y = matrix.m[13];
            tt.z = matrix.m[14];
            tt.w = 1.0f;
            Model_GetBounds(model, (Vec4 *)&v0, (Vec4 *)&av1);
            Vfpu_Mat4Identity(&matrix);
            Vfpu_Mat4Translate(&matrix, &matrix, &tt);
            d = Box_GetDistance((Vec4 *)&cameraPos, (Vec4 *)&v0, (Vec4 *)&av1, &matrix);
        } else {
            Vec3WA delta;
            Sub(delta, g_ScriptContext.object->position, cameraPos);
            cameraPos = delta;
            d = Vfpu_Sqrtf(cameraPos.x * cameraPos.x + cameraPos.y * cameraPos.y + cameraPos.z * cameraPos.z);
        }
        script->res2 = script->res = 1;
        float f = (g_ScriptContext.object->drawDistance - d) / 5.0f;
        if (f > 1.0f)
            f = 1.0f;
        else if (f <= 0.0f) {
            script->res = 0;
            f = 0.0f;
            script->res2 = 0;
        }
        if (model)
            SetAlpha(model, f);
        g_ScriptContext.object->alpha = f;
        break;
    }
    case 16:
        SetShape(script);
        break;
    case 18: {
        Mat4A matrix;
        UpdateModel(script, a, matrix);
        break;
    }
    case 19:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_BuildMatrix((Model *)*a);
        break;
    case 20: {
        Vec3 v;
        SpawnEffectAtOffset(script, a, b, c, v);
        break;
    }
    case 21:
        IsSilentTreasureTaken(script);
        break;
    case 22: {
        Vec3WA delta;
        Vec4A dir;
        float *fa;
        float *maxTurnDeg;
        float *fc;
        Vec3WA tmp;
        Vec4A q;
        float yaw;
        Mat4A matrix;
        float pitch;
        float limit;
        float diff;
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fa, (int **)&maxTurnDeg);
        script->pc = Script_ReadOperand(script, script->pc, (int **)&fc);
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 1.0f;
        q.w = 1.0f;
        Vec4A *pq = &q;
        tmp = g_ScriptContext.object->moveTarget;
        Sub(delta, tmp, g_ScriptContext.object->position);
        tmp = delta;
        yaw = sceVfpuScalarAtan2(tmp.x, tmp.z);
        pitch = Vec3_GetPitch((Vec3 *)&tmp);
        diff = Angle_AbsDiffRad(yaw, g_ScriptContext.object->rotation.y);
        limit = *maxTurnDeg * 0.017453292f;
        if (limit < diff)
            yaw = g_ScriptContext.object->rotation.y + limit;
        if (diff < -0.017453292f * *maxTurnDeg)
            yaw = g_ScriptContext.object->rotation.y - limit;
        diff = Angle_AbsDiffRad(pitch, g_ScriptContext.object->rotation.x);
        limit = *fc * 0.017453292f;
        if (limit < diff)
            pitch = g_ScriptContext.object->rotation.x + limit;
        if (diff < *fc * -0.017453292f)
            pitch = g_ScriptContext.object->rotation.x - limit;
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotX(&matrix, &matrix, pitch);
        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
        Vfpu_Mat4TransformVec4(pq, &matrix, pq);
        g_ScriptContext.object->rotation.x = pitch;
        g_ScriptContext.object->rotation.y = yaw;
        q = Scaled(dir = Dir(q), *fa);
        g_ScriptContext.object->position.x = g_ScriptContext.object->position.x + q.x;
        g_ScriptContext.object->position.y = g_ScriptContext.object->position.y + q.y;
        g_ScriptContext.object->position.z = g_ScriptContext.object->position.z + q.z;
        break;
    }
    case 23: {
        Vec3WA pos;
        Vec3WA scale;
        Vec3WA rot;
        SpawnFromActor(script, a, pos, scale, rot);
        break;
    }
    case 24: {
        float *fa;
        float *fb;
        SetMoveTarget(script, a, fa, fb);
        break;
    }
    case 25: {
        float *fc;
        StartTrail(script, a, b, fc);
        break;
    }
    case 26:
        DeleteTask(script, a);
        break;
    case 27: {
        Vec3WA d0;
        Vec3WA d1;
        float *fa;
        HasReachedTarget(script, d0, d1, fa);
        break;
    }
    case 28:
        NewModelInstance(script, a);
        break;
    case 29:
        SetPaletteAnim(script, a);
        break;
    case 30:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Update(&((FieldModel *)*a)->paletteAnim);
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Apply(&((FieldModel *)*a)->paletteAnim);
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Restore(&((FieldModel *)*a)->paletteAnim);
        break;
    case 33:
        FieldObj_UpdateAll();
        FieldObj_UpdateManual();
        script->pc += 1;
        break;
    case 34: {
        float *f;
        SetRadius(script, f);
        break;
    }
    case 35:
        ScriptOp_FieldObjStub(g_ScriptContext.object);
        script->pc += 1;
        break;
    case 36:
        FieldObj_SetTakenFlag(g_ScriptContext.object);
        script->pc += 1;
        break;
    case 37: {
        Mat4A matrix;
        Vec4A t;
        AddCollision(script, a, matrix, t);
        break;
    }
    case 38:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetDoor(*a, *b);
        break;
    case 39:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        switch (*a) {
        case 0:
            g_ScriptContext.object->position.x = g_ScriptContext.object->position.x + F(0);
            g_ScriptContext.object->position.y = g_ScriptContext.object->position.y + F(1);
            g_ScriptContext.object->position.z = g_ScriptContext.object->position.z + F(2);
            break;
        case 1:
        case 2:
            g_ScriptContext.object->position.x =
                g_ScriptContext.object->position.x + sinf(g_ScriptContext.object->rotation.y) * F(0);
            g_ScriptContext.object->position.z =
                g_ScriptContext.object->position.z + cosf(g_ScriptContext.object->rotation.y) * F(0);
            break;
        }
        script->pc += 3;
        break;
    case 40:
        g_ScriptContext.object->alpha = g_ScriptContext.object->alpha - ((float *)script->pc)[1];
        if (g_ScriptContext.object->alpha > 0.0f)
            return 0;
        g_ScriptContext.object->alpha = 0.0f;
        script->pc += 2;
        break;
    case 41:
        FadeIn(script);
        break;
    case 42:
        FollowTargetActor(script, a);
        break;
    case 43:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetSwitch(*a, *b);
        break;
    case 44:
        IsTreasureTaken(script);
        break;
    case 45:
        SetDisabled(script, a, b);
        break;
    case 46:
        FieldObj_UpdateSinking(g_ScriptContext.object);
        script->pc += 1;
        break;
    case 47:
        TestFlags(script, a, b);
        break;
    case 48:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetHidden((char *)script->pc, *a, *b);
        SkipString(script);
        break;
    case 49:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleChocolate(*a, *b);
        break;
    case 50:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv1(*a, *b);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv2(*a, *b);
        break;
    case 52:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv3(*a, *b);
        break;
    case 53: {
        Model *model = 0;
        if (script->pc[1] > 1 && script->pc[1] == 3)
            model = ((Model **)script->owner->vars)[script->pc[2]];
        if (model) {
            float d = 0.0f;
            if (script->pc[3] < 2 && script->pc[3] >= 0)
                d = ((float *)script->pc)[4];
            Model_UpdateAnims(model);
            Model_UpdateTweens(model);
            g_ScriptContext.object->alpha = g_ScriptContext.object->alpha - d;
            if (g_ScriptContext.object->alpha > 0.0f) {
                SetAlpha(model, g_ScriptContext.object->alpha);
                return 0;
            }
            g_ScriptContext.object->alpha = 0.0f;
            SetAlpha(model, g_ScriptContext.object->alpha);
            script->pc += 5;
        }
        break;
    }
    case 54:
        IsModelLoaded(script, a);
        break;
    case 55:
        SetScriptModel(script, a, b);
        break;
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleRaniDoor(*a, *b);
        break;
    case 57:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleJinakoDoor(*a, *b);
        break;
    case 58:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetHiddenById(*a, *b);
        break;
    case 59: {
        Vec3 p;
        Vec3 r;
        SpawnEffectHere(script, p, r);
        break;
    }
    case 60:
        FieldObj_SetCheckpointActive(-1, script->pc[2]);
        script->pc += 3;
        break;
    case 61:
        SetMotionPlaying(script);
        break;
    case 62:
        SetMotionFrame(script);
        break;
    case 63:
        SetDrawn(script);
        break;
    case 64:
        FieldObj_ToggleShield(script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 65:
        StartFadeByName(script);
        break;
    case 66:
        if (g_ScriptContext.object)
            FieldObj_UpdateFade(g_ScriptContext.object);
        script->pc += 1;
        break;
    case 67:
        if (script->pc[1])
            FieldObj_DarkenAll();
        else
            FieldObj_RestoreColorAll();
        script->pc += 2;
        break;
    case 68:
        SetSecondName(script, a);
        break;
    case 69:
        AttachToActor(script);
        break;
    case 70:
        DetachFromActor(script);
        break;
    case 71: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = AFTER_STRING(script->pc, n = strlen(name) + 1, 0);
        int *q = script->pc;
        int k = q[1];
        float x = ((float *)q)[2];
        float y = ((float *)q)[3];
        float z = ((float *)q)[4];
        int e = q[5];
        Pos3W v(x, y, z);
        FieldObj_MoveByName(name, k, v, e);
        script->pc += 6;
        break;
    }
    case 72: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = AFTER_STRING(script->pc, n = strlen(name) + 1, 0);
        int *q = script->pc;
        int k = q[1];
        Pos3W v(((float *)q)[2], ((float *)q)[3], ((float *)q)[4]);
        FieldObj_SetPosByName(name, k, v);
        script->pc += 5;
        break;
    }
    case 73:
        StartFade(script);
        break;
    case 74: {
        Vec3 p;
        Vec3 r;
        SpawnEffectAtObject(script, p, r);
        break;
    }
    }
    return script->pc;
}

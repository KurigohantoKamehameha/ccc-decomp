#include "game/ref.h"
#include "game/addr.h"
#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/dispatch.h"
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
#include "game/actor_kinds.h"
#include "game/model.h"

using namespace vec_ops;

inline Vec4A Dir(const Vec4A &vector)
{
    Vec4A unit;
    Vfpu_Vec4Normalize3(&unit, &vector);
    unit.w = 0.0f;
    return unit;
}

inline Vec4A Scaled(const Vec4A &vector, float scale)
{
    Vec4A scaled;
    Vfpu_Vec4Scale(&scaled, &vector, scale);
    return scaled;
}

inline void SetPos(Model *model, const Vec3WA *position)
{
    if (position) {
        model->position.x = position->x;
        model->position.y = position->y;
        model->position.z = position->z;
    }
}

inline void SetRot(Model *model, const float *rotation)
{
    model->rotation.x = rotation[0];
    model->rotation.y = rotation[1];
    model->rotation.z = rotation[2];
}

inline void SetAlpha(Model *model, float alpha)
{
    model->flags |= MODEL_ALPHA_SET;
    model->alpha = (int)(alpha * 255.0f);
}

struct Deletable {
    char p[0x44];
    VTABLE
    VIRTUAL_DTOR(Deletable);
};

#define SELF g_ScriptContext.object
#define F(k) (((float *)script->pc)[k])

FORCE_INLINE void AimAtOwnersTarget(float *&distance, float *&height)
{
    if (SELF->actor->nearestTarget) {
        Actor_GetPos((Actor *)SELF->actor->nearestTarget, &SELF->moveTarget);
        SELF->moveTarget.y += *height;
    } else {
        float yaw = Actor_GetYaw(SELF->actor);
        SELF->moveTarget.x = SELF->position.x + sinf(yaw) * *distance;
        SELF->moveTarget.y = SELF->position.y + *height;
        SELF->moveTarget.z = SELF->position.z + cosf(yaw) * *distance;
    }
}

FORCE_INLINE void AimAtOwner(float *&height)
{
    Actor_GetPos(SELF->actor, &SELF->moveTarget);
    SELF->moveTarget.y += *height;
}

FORCE_INLINE void AimAhead(float *&distance, float *&height)
{
    SELF->moveTarget.x = SELF->position.x + sinf(SELF->rotation.y) * *distance;
    SELF->moveTarget.y = SELF->position.y + *height;
    SELF->moveTarget.z = SELF->position.z + cosf(SELF->rotation.y) * *distance;
}

FORCE_INLINE void AimAtFoundActor(float *&sideways, float *&height)
{
    Actor *actor = 0;
    if (SELF->flags & FIELD_OBJ_TOUCHED_BY_PLAYER)
        actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    else if (SELF->flags & FIELD_OBJ_TOUCHED_BY_ENEMY)
        actor = Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
    if (actor) {
        SELF->moveTarget = actor->position;
        SELF->moveTarget.x += *sideways;
        SELF->moveTarget.y += *height;
    } else {
        SELF->moveTarget.x = 0.0f;
        SELF->moveTarget.y = 0.0f;
        SELF->moveTarget.z = 0.0f;
    }
}

FORCE_INLINE void SpawnByName(
    Script *script, int *&a, int *&b, Vec3WA &pos, Vec3WA &scale, Vec3WA &rot, int &scriptId, int &entry)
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
    if (FieldObj_FindScriptEntry(-1, (const char *)(p + 6), &scriptId, &entry)) {
        fieldObj = FieldObj_New(g_FieldObjLists[*a], scriptId, entry, &pos, ps, &rot, 0, 0);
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
                BgField_LoadCurrentFld((FieldObj *)fieldObj, i);
                strcpy(fieldObj->name, (char *)script->pc + 0x18);
                FieldObj_DrawFirstUnlessBarrier(fieldObj);
            }
        }
    }
    if (fieldObj)
        fieldObj->markerId = *b;
    script->res2 = script->res = (Addr)fieldObj;
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen((char *)script->pc + 0x18) + 1, 6);
}

FORCE_INLINE void SetDrawDistance(Script *script, int *&address, float *&distance)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &address, (int **)&distance);
    FieldObj *fieldObj = (FieldObj *)AS_POINTER(*address);
    if (fieldObj)
        fieldObj->drawDistance = *distance;
}

FORCE_INLINE void SpawnProp(Script *script, int *&list, int *&propId, Vec3WA &position, Vec3WA &scale, Vec3WA &rotation,
    int &scriptId, int &entry)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &list, &propId);
    float *args = (float *)script->pc;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    FieldObj *fieldObj = 0;
    position.x = args[0];
    position.y = args[1];
    position.z = args[2];
    Vec3WA *inMemory = &scale;
    rotation.x = args[3] * 0.017453292f;
    rotation.y = args[4] * 0.017453292f;
    rotation.z = args[5] * 0.017453292f;
    entry = 0;
    scriptId = 0;
    FieldModel *model = (FieldModel *)FieldAsset_GetProp(*propId);
    if (model) {
        FieldObj_FindScriptEntry(-1, model->name, &scriptId, &entry);
        fieldObj = FieldObj_New(g_FieldObjLists[*list], scriptId, entry, &position, inMemory, &rotation, 0,
            FieldModel_AcquireInstance(model));
        if (fieldObj)
            strcpy(fieldObj->name, model->name);
    }
    script->res2 = script->res = (Addr)fieldObj;
    script->pc += 6;
}

FORCE_INLINE void SetObjectFlags(Script *script, int *&address, int *&flags)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &address, &flags);
    FieldObj *fieldObj = (FieldObj *)AS_POINTER(*address);
    if (fieldObj)
        fieldObj->flags |= *flags;
}

FORCE_INLINE void SetObjectId(Script *script, int *&address, int *&id)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &address, &id);
    FieldObj *fieldObj = (FieldObj *)AS_POINTER(*address);
    if (fieldObj)
        fieldObj->id = *id;
}

FORCE_INLINE void LoadModel(Script *script, int *&instanceCount, int *&loadFlags)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &instanceCount, &loadFlags);
    Addr model = (Addr)FieldModel_New((char *)script->pc, *instanceCount, (short)*loadFlags, 0, 1.0f);
    script->res2 = script->res = model;
    SkipString(script);
}

FORCE_INLINE void AcquireModelInstance(Script *script, int *&slot)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &slot);
    Addr instance =
        (Addr)FieldModel_AcquireInstance(((REF(FieldModel) *)g_FieldObjScripts[SELF->scriptId].vars)[*slot]);
    script->res = instance;
    script->res2 = instance;
}

FORCE_INLINE void ShowModel(Script *script, int *&address)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &address);
    Model *model = (Model *)AS_POINTER(*address);
    SetPos(model, &SELF->position);
    SetRot(model, &SELF->rotation.x);
    Model_SetScale(model, SELF->scale.x * 0.1f);
    SetAlpha(model, SELF->alpha);
    if (SELF->vars)
        *SELF->vars = model;
    SELF->originalColor = model->color;
}

FORCE_INLINE void SetShape(Script *script)
{
    int offset = script->pc[1];
    SELF->shape = (script->base + offset);
    script->pc += 2;
}

FORCE_INLINE void UpdateModel(Script *script, int *&address, Mat4A &turn)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &address);
    Model *model = (Model *)AS_POINTER(*address);
    Model_UpdateAnims(model);
    Model_UpdateTweens(model);
    if (SELF->flags & FIELD_OBJ_FACES_CAMERA) {
        Mat4A *matrix = ((Mat4A *)&model->matrix);
        Mat4A *camera = (Mat4A *)GameCamera_GetInverseRotation(g_Camera);
        Model_BuildMatrix(model);
        Vfpu_Mat4Mul(matrix, matrix, camera);
    } else if (SELF->flags & FIELD_OBJ_TURNS_TO_CAMERA) {
        Mat4A *matrix = ((Mat4A *)&model->matrix);
        Vfpu_Mat4Identity(&turn);
        sceVfpuMatrix4RotY(&turn, &turn, -GameCamera_GetYaw(g_Camera));
        Model_BuildMatrix(model);
        Vfpu_Mat4Mul(matrix, matrix, &turn);
    }
}

FORCE_INLINE void SpawnEffectAtOffset(Script *script, int *&group, int *&pack, int *&number, Vec3 &position)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &group, &pack);
    script->pc = Script_ReadOperand(script, script->pc, &number);
    Effect *effect = (Effect *)EffectSystem_Create(*group << 24 | *pack << 12 | *number, 1);
    if (effect) {
        position.x = SELF->position.x + F(0);
        position.y = SELF->position.y + F(1);
        position.z = SELF->position.z + F(2);
        effect->position = position;
    }
    script->res2 = script->res = (Addr)effect;
    script->pc += 3;
}

FORCE_INLINE void IsSilentTreasureTaken(Script *script)
{
    script->res2 = script->res = 0;
    AreaShape *area = AreaShape_FindByFieldObj(SELF);
    if (area) {
        TreasureEntry *table = Treasure_GetTable();
        if (table) {
            TreasureEntry *entry = table + (area->shape->id >> 16);
            if (entry->silent) {
                int taken = Flag_GetRareTreasure(entry->flagId);
                script->res = taken;
                script->res2 = taken;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SpawnFromActor(Script *script, int *&entry, Vec3WA &position, Vec3WA &scale, Vec3WA &rotation)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &entry);
    if (g_ScriptContext.actor) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Vec3WA *inMemory = &scale;
        position.x = g_ScriptContext.effectPosition.x;
        position.y = g_ScriptContext.effectPosition.y;
        position.z = g_ScriptContext.effectPosition.z;
        rotation.x = g_ScriptContext.effectRotation.x;
        rotation.y = g_ScriptContext.effectRotation.y;
        rotation.z = g_ScriptContext.effectRotation.z;
        FieldObj *fieldObj = FieldObj_New(g_FieldObjLists[g_ScriptContext.actor->group],
            g_ScriptContext.actor->scriptSlot + 10, *entry, &position, inMemory, &rotation, 0, 0);
        if (fieldObj) {
            fieldObj->actor = g_ScriptContext.actor;
            fieldObj->flags |= FIELD_OBJ_SPAWNED_BY_ACTOR;
        }
        script->res2 = script->res = (Addr)fieldObj;
    } else {
        script->res2 = script->res = 0;
    }
}

FORCE_INLINE void SetMoveTarget(Script *script, int *&mode, float *&distance, float *&height)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&distance, (int **)&height);
    script->pc = Script_ReadOperand(script, script->pc, &mode);
    switch (*mode) {
    case 1:
        AimAtOwner(height);
        return;
    case 0:
        AimAtOwnersTarget(distance, height);
        return;
    case 2:
        AimAhead(distance, height);
        return;
    case 3:
        AimAtFoundActor(distance, height);
        return;
    }
}

FORCE_INLINE void StartTrail(Script *script, int *&color, int *&edgeColor, float *&width)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &color, &edgeColor);
    script->pc = Script_ReadOperand(script, script->pc, (int **)&width);
    void *trail = 0;
    void *memory = Mem_New(0x280);
    if (memory) {
        TrailTask_Ctor(memory, &SELF->position, *color, *edgeColor, *width);
        trail = memory;
    }
    script->res2 = script->res = (Addr)trail;
}

FORCE_INLINE void DeleteTask(Script *script, int *&address)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &address);
    Deletable *task = (Deletable *)AS_POINTER(*address);
    delete task;
}

FORCE_INLINE void HasReachedTarget(Script *script, Vec3WA &difference, Vec3WA &toTarget, float *&reach)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&reach);
    Sub(difference, SELF->moveTarget, SELF->position);
    toTarget = difference;
    float distance = Vfpu_Sqrtf(toTarget.x * toTarget.x + toTarget.y * toTarget.y + toTarget.z * toTarget.z);
    script->res2 = (distance <= *reach) ? (script->res = 1) : (script->res = 0);
}

FORCE_INLINE void NewModelInstance(Script *script, int *&modelId)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &modelId);
    Addr instance = (Addr)FieldModel_NewInstance((REF(int) *)(void *)FieldAsset_GetModel(*modelId));
    script->res2 = script->res = instance;
}

FORCE_INLINE void SetPaletteAnim(Script *script, int *&modelId)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &modelId);
    void *model = (void *)FieldAsset_GetModel(*modelId);
    int *args = script->pc;
    FieldModel_SetPaletteAnim((FieldModel *)model, args[0], args[1], args[2], args[3], args[4], ((float *)args)[5]);
    script->pc += 6;
}

FORCE_INLINE void SetRadius(Script *script, float *&radius)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&radius);
    FieldObj_SetRadiusByName((char *)script->pc, *radius);
    SkipString(script);
}

FORCE_INLINE void AddCollision(Script *script, int *&collisionId, Mat4A &matrix, Vec4A &position)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &collisionId);
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, SELF->rotation.y);
    position.x = SELF->position.x;
    position.y = SELF->position.y;
    position.z = SELF->position.z;
    position.w = 1.0f;
    Vfpu_Mat4Translate(&matrix, &matrix, &position);
    BgField_GetCollisionList();
    SELF->collisionData = (void *)FieldAsset_GetCollision(*collisionId);
    SELF->collision = (Collision *)FieldAsset_AddCollision((Addr)SELF->collisionData, 0, &matrix);
    script->res2 = script->res = (Addr)SELF->collision;
}

FORCE_INLINE void FadeIn(Script *script)
{
    SELF->alpha += ((float *)script->pc)[1];
    if (SELF->alpha < 0.0f)
        SELF->alpha = 0.0f;
    else if (SELF->alpha > 1.0f)
        SELF->alpha = 1.0f;
    script->pc += 2;
}

FORCE_INLINE void FollowTargetActor(Script *script, int *&address)
{
    void *actor;
    script->pc = Script_ReadOpOperand(script, script->pc, &address);
    Addr model = *address;
    if (SELF->flags & FIELD_OBJ_TOUCHED_BY_PLAYER)
        actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    else
        actor = Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
    SELF->position = ((Actor *)actor)->position;
    SetPos((Model *)model, &SELF->position);
}

FORCE_INLINE void IsTreasureTaken(Script *script)
{
    script->res2 = script->res = 0;
    AreaShape *area = AreaShape_FindByFieldObj(SELF);
    int rare = FieldObj_IsRareTreasure(SELF);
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

FORCE_INLINE void SetDisabled(Script *script, int *&id, int *&disabled)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &id, &disabled);
    FieldObj_SetDisabled((char *)script->pc, *id, *disabled);
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_UpdatePartCollisions((Addr)bgField);
    SkipString(script);
}

FORCE_INLINE void TestFlags(Script *script, int *&id, int *&flags)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &id, &flags);
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, *id);
    script->res2 = script->res = 0;
    if (fieldObj && (fieldObj->flags & *flags)) {
        script->res = 1;
        script->res2 = 1;
    }
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen((const char *)script->pc) + 1, 0);
}

FORCE_INLINE void IsModelLoaded(Script *script, int *&modelId)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &modelId);
    void *model = (void *)FieldAsset_GetModel(*modelId);
    script->res2 = model ? (script->res = 1) : (script->res = 0);
}

FORCE_INLINE void SetScriptModel(Script *script, int *&slot, int *&model)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &slot, &model);
    ((REF(void) *)g_FieldObjScripts[SELF->scriptId].vars)[*slot] = (void *)AS_POINTER(*model);
    int value = *model;
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void SpawnEffectOn(FieldObj *fieldObj, int effectId, Vec3 &position, Vec3 &rotation)
{
    Effect *effect =
        (Effect *)EffectSystem_CreateWithCallback(effectId, 1, (unsigned char *)((void (*)())FieldEffect_Add));
    if (effect) {
        position.x = fieldObj->position.x;
        position.y = fieldObj->position.y;
        position.z = fieldObj->position.z;
        rotation.x = fieldObj->rotation.x;
        rotation.y = fieldObj->rotation.y;
        rotation.z = fieldObj->rotation.z;
        effect->position = position;
        effect->rotation = rotation;
    }
}

FORCE_INLINE void SpawnEffectHere(Script *script, Vec3 &position, Vec3 &rotation)
{
    int effectId = script->pc[2];
    FieldObj *fieldObj = SELF;
    if (fieldObj) {
        SpawnEffectOn(fieldObj, effectId, position, rotation);
    }
    script->pc += 3;
}

FORCE_INLINE void SetMotionPlaying(Script *script)
{
    int id = script->pc[1];
    int playing = script->pc[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, id);
    if (fieldObj && fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (model) {
            if (playing)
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
    float frame = ((float *)script->pc)[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((char *)script->pc, id);
    if (fieldObj && fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (model) {
            if (!(frame < Motion_GetLength((Motion *)model->motion)))
                frame = Motion_GetLength((Motion *)model->motion);
            model->frame = frame;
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
    int drawn = script->pc[2];
    FieldObj *fieldObj = FieldObj_FindByName((char *)(script->pc + 3), id);
    if (fieldObj) {
        if (drawn)
            fieldObj->drawFlags &= ~FIELD_OBJ_HIDDEN;
        else
            fieldObj->drawFlags |= FIELD_OBJ_HIDDEN;
    }
    script->pc += 3;
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen((char *)script->pc) + 1, 0);
}

FORCE_INLINE void StartObjectFade(FieldObj *fieldObj, int frames, float from, float to)
{
    fieldObj->fadeFrame = 0;
    fieldObj->fadeFrames = frames;
    fieldObj->alpha = from;
    fieldObj->alphaFrom = from;
    fieldObj->alphaTo = to;
    if (fieldObj->drawFlags & FIELD_OBJ_DRAWN_FIRST)
        fieldObj->drawFlags &= ~FIELD_OBJ_DRAWN_FIRST;
    if (to == 0.0f)
        fieldObj->drawFlags |= FIELD_OBJ_DRAWN_LAST;
    else
        fieldObj->drawFlags &= ~FIELD_OBJ_DRAWN_LAST;
}

FORCE_INLINE void StartFadeByName(Script *script)
{
    int id = script->pc[1];
    int frames = script->pc[2];
    float from = ((float *)script->pc)[3];
    float to = ((float *)script->pc)[4];
    int *name = script->pc + 5;
    FieldObj *fieldObj = FieldObj_FindByName((char *)name, id);
    if (fieldObj) {
        StartObjectFade(fieldObj, frames, from, to);
    }
    script->pc += 5;
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen((const char *)name) + 1, 0);
}

FORCE_INLINE void SetSecondName(Script *script, int *&address)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &address);
    char *name = (char *)script->pc;
    FieldObj *fieldObj = (FieldObj *)AS_POINTER(*address);
    if (fieldObj) {
        unsigned int length = strlen(name);
        if (length >= 0x20)
            length = 0x1F;
        memcpy(fieldObj->name2, name, length);
    }
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen(name) + 1, 0);
}

FORCE_INLINE void AttachToActor(Script *script)
{
    const char *name = (const char *)(script->pc + 1);
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen(name) + 1, 0);
    int *args = script->pc;
    int id = args[1];
    int actorId = args[2];
    int bone = args[3];
    script->pc += 4;
    FieldObj_AttachToActor(name, id, actorId, bone);
}

FORCE_INLINE void DetachFromActor(Script *script)
{
    const char *name = (const char *)(script->pc + 1);
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen(name) + 1, 0);
    int *args = script->pc;
    int id = args[1];
    script->pc += 2;
    FieldObj_DetachFromActor(name, id);
}

FORCE_INLINE void StartFade(Script *script)
{
    FieldObj *fieldObj = SELF;
    float from = ((float *)script->pc)[1];
    float to = ((float *)script->pc)[2];
    float frames = ((float *)script->pc)[3];
    if (fieldObj) {
        fieldObj->fadeFrame = 0;
        fieldObj->fadeFrames = (int)frames;
        fieldObj->alpha = from;
        fieldObj->alphaFrom = from;
        fieldObj->alphaTo = to;
        if (fieldObj->drawFlags & FIELD_OBJ_DRAWN_FIRST)
            fieldObj->drawFlags &= ~FIELD_OBJ_DRAWN_FIRST;
        if (to == 0.0f)
            fieldObj->drawFlags |= FIELD_OBJ_DRAWN_LAST;
        else
            fieldObj->drawFlags &= ~FIELD_OBJ_DRAWN_LAST;
    }
    script->pc += 4;
}

FORCE_INLINE void SpawnEffectAtObject(Script *script, Vec3 &position, Vec3 &rotation)
{
    int effectId = script->pc[2];
    FieldObj *fieldObj = FieldObj_FindById(script->pc[1]);
    if (fieldObj) {
        SpawnEffectOn(fieldObj, effectId, position, rotation);
    }
    script->pc += 3;
}

FORCE_INLINE void MoveObject(Script *script, int *&mode, int *&unused)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &mode, &unused);
    switch (*mode) {
    case 0:
        SELF->position.x += F(0);
        SELF->position.y += F(1);
        SELF->position.z += F(2);
        break;
    case 1:
    case 2:
        SELF->position.x += sinf(SELF->rotation.y) * F(0);
        SELF->position.z += cosf(SELF->rotation.y) * F(0);
        break;
    }
    script->pc += 3;
}

// Operands and vectors stay in the case: as locals of the helpers they change the stack order.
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
        int scriptId;
        int entry;
        SpawnByName(script, a, b, pos, scale, rot, scriptId, entry);
        break;
    }
    case 4: {
        float *distance;
        SetDrawDistance(script, a, distance);
        break;
    }
    case 5: {
        Vec3WA position;
        Vec3WA scale;
        Vec3WA rotation;
        int scriptId;
        int entry;
        SpawnProp(script, a, b, position, scale, rotation, scriptId, entry);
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
        FieldModel_Delete(((REF(FieldModel) *)g_FieldObjScripts[SELF->scriptId].vars)[*a]);
        break;
    case 12:
        AcquireModelInstance(script, a);
        break;
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldModel_ReleaseInstance(
            ((REF(FieldModel) *)g_FieldObjScripts[SELF->scriptId].vars)[*a], (Model *)AS_POINTER(*b));
        break;
    case 14:
        ShowModel(script, a);
        break;
    case 15: {
        Vec3WA cameraPos;
        Vec3 boundsMin;
        Vec3 boundsMax;
        Vec4A bonePosition;
        Mat4A matrix;
        float distance;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        void *actor = Actor_FindByKind(g_Camera->actorKind);
        Model *model = (Model *)AS_POINTER(*a);
        if (actor) {
            Actor_GetPos((Actor *)actor, &cameraPos);
        } else {
            Vec3WA target;
            Vec3WA *inMemory = &target;
            target.x = g_Camera->target.x;
            target.y = g_Camera->target.y;
            target.z = g_Camera->target.z;
            cameraPos = target;
        }
        if (model) {
            Model_GetBoneWorldMatrix(model, 0, &matrix);
            bonePosition.x = matrix.m[12];
            bonePosition.y = matrix.m[13];
            bonePosition.z = matrix.m[14];
            bonePosition.w = 1.0f;
            // Original bug: this function gives the upper corner first, so the two are swapped.
            Model_GetBounds(model, (Vec4 *)&boundsMin, (Vec4 *)&boundsMax);
            Vfpu_Mat4Identity(&matrix);
            Vfpu_Mat4Translate(&matrix, &matrix, &bonePosition);
            distance = Box_GetDistance((Vec4 *)&cameraPos, (Vec4 *)&boundsMin, (Vec4 *)&boundsMax, &matrix);
        } else {
            Vec3WA delta;
            Sub(delta, SELF->position, cameraPos);
            cameraPos = delta;
            distance = Vfpu_Sqrtf(cameraPos.x * cameraPos.x + cameraPos.y * cameraPos.y + cameraPos.z * cameraPos.z);
        }
        script->res2 = script->res = 1;
        float alpha = (SELF->drawDistance - distance) / 5.0f;
        if (alpha > 1.0f)
            alpha = 1.0f;
        else if (alpha <= 0.0f) {
            script->res = 0;
            alpha = 0.0f;
            script->res2 = 0;
        }
        if (model)
            SetAlpha(model, alpha);
        SELF->alpha = alpha;
        break;
    }
    case 16:
        SetShape(script);
        break;
    case 18: {
        Mat4A turn;
        UpdateModel(script, a, turn);
        break;
    }
    case 19:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_BuildMatrix((Model *)AS_POINTER(*a));
        break;
    case 20: {
        Vec3 position;
        SpawnEffectAtOffset(script, a, b, c, position);
        break;
    }
    case 21:
        IsSilentTreasureTaken(script);
        break;
    case 22: {
        Vec3WA delta;
        Vec4A direction;
        float *distance;
        float *maxYawTurn;
        float *maxPitchTurn;
        Vec3WA toTarget;
        Vec4A step;
        float yaw;
        Mat4A turn;
        float pitch;
        float limit;
        float difference;
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&distance, (int **)&maxYawTurn);
        script->pc = Script_ReadOperand(script, script->pc, (int **)&maxPitchTurn);
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = 1.0f;
        step.w = 1.0f;
        Vec4A *stepPointer = &step;
        toTarget = SELF->moveTarget;
        Sub(delta, toTarget, SELF->position);
        toTarget = delta;
        yaw = sceVfpuScalarAtan2(toTarget.x, toTarget.z);
        pitch = Vec3_GetPitch((Vec3 *)&toTarget);
        difference = Angle_AbsDiffRad(yaw, SELF->rotation.y);
        limit = *maxYawTurn * 0.017453292f;
        if (limit < difference)
            yaw = SELF->rotation.y + limit;
        if (difference < -0.017453292f * *maxYawTurn)
            yaw = SELF->rotation.y - limit;
        difference = Angle_AbsDiffRad(pitch, SELF->rotation.x);
        limit = *maxPitchTurn * 0.017453292f;
        if (limit < difference)
            pitch = SELF->rotation.x + limit;
        if (difference < *maxPitchTurn * -0.017453292f)
            pitch = SELF->rotation.x - limit;
        Vfpu_Mat4Identity(&turn);
        sceVfpuMatrix4RotX(&turn, &turn, pitch);
        sceVfpuMatrix4RotY(&turn, &turn, yaw);
        Vfpu_Mat4TransformVec4(stepPointer, &turn, stepPointer);
        SELF->rotation.x = pitch;
        SELF->rotation.y = yaw;
        step = Scaled(direction = Dir(step), *distance);
        SELF->position.x += step.x;
        SELF->position.y += step.y;
        SELF->position.z += step.z;
        break;
    }
    case 23: {
        Vec3WA position;
        Vec3WA scale;
        Vec3WA rotation;
        SpawnFromActor(script, a, position, scale, rotation);
        break;
    }
    case 24: {
        float *distance;
        float *height;
        SetMoveTarget(script, a, distance, height);
        break;
    }
    case 25: {
        float *width;
        StartTrail(script, a, b, width);
        break;
    }
    case 26:
        DeleteTask(script, a);
        break;
    case 27: {
        Vec3WA difference;
        Vec3WA toTarget;
        float *reach;
        HasReachedTarget(script, difference, toTarget, reach);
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
            PaletteAnim_Update(&((FieldModel *)AS_POINTER(*a))->paletteAnim);
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Apply(&((FieldModel *)AS_POINTER(*a))->paletteAnim);
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Restore(&((FieldModel *)AS_POINTER(*a))->paletteAnim);
        break;
    case 33:
        FieldObj_UpdateAll();
        FieldObj_UpdateManual();
        script->pc += 1;
        break;
    case 34: {
        float *radius;
        SetRadius(script, radius);
        break;
    }
    case 35:
        ScriptOp_FieldObjStub(SELF);
        script->pc += 1;
        break;
    case 36:
        FieldObj_SetTakenFlag(SELF);
        script->pc += 1;
        break;
    case 37: {
        Mat4A matrix;
        Vec4A position;
        AddCollision(script, a, matrix, position);
        break;
    }
    case 38:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetDoor(*a, *b);
        break;
    case 39:
        MoveObject(script, a, b);
        break;
    case 40:
        SELF->alpha -= ((float *)script->pc)[1];
        if (SELF->alpha > 0.0f)
            return 0;
        SELF->alpha = 0.0f;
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
        FieldObj_UpdateSinking(SELF);
        script->pc += 1;
        break;
    case 47:
        TestFlags(script, a, b);
        break;
    case 48:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetAnimPlaying((char *)script->pc, *a, *b);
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
            model = ((REF(Model) *)script->owner->vars)[script->pc[2]];
        if (model) {
            float d = 0.0f;
            if (script->pc[3] < 2 && script->pc[3] >= 0)
                d = ((float *)script->pc)[4];
            Model_UpdateAnims(model);
            Model_UpdateTweens(model);
            SELF->alpha -= d;
            if (SELF->alpha > 0.0f) {
                SetAlpha(model, SELF->alpha);
                return 0;
            }
            SELF->alpha = 0.0f;
            SetAlpha(model, SELF->alpha);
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
        Vec3 position;
        Vec3 rotation;
        SpawnEffectHere(script, position, rotation);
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
        if (SELF)
            FieldObj_UpdateFade(SELF);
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
        int *args = script->pc;
        int id = args[1];
        float x = ((float *)args)[2];
        float y = ((float *)args)[3];
        float z = ((float *)args)[4];
        int duration = args[5];
        Pos3W position(x, y, z);
        FieldObj_MoveByName(name, id, position, duration);
        script->pc += 6;
        break;
    }
    case 72: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = AFTER_STRING(script->pc, n = strlen(name) + 1, 0);
        int *args = script->pc;
        int id = args[1];
        Pos3W position(((float *)args)[2], ((float *)args)[3], ((float *)args)[4]);
        FieldObj_SetPosByName(name, id, position);
        script->pc += 5;
        break;
    }
    case 73:
        StartFade(script);
        break;
    case 74: {
        Vec3 position;
        Vec3 rotation;
        SpawnEffectAtObject(script, position, rotation);
        break;
    }
    }
    return script->pc;
}

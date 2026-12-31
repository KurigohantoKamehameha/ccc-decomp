#include "game/ref.h"
#include "game/addr.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/dialog_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_status_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/game_flags.h"
#include "game/nav_grid_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/field_scene.h"
#include "game/model_ops.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/treasure_funcs.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"
#include "game/battle_param.h"
#include "game/actor_kinds.h"

using namespace vec_ops;

#define F(k) (((float *)script->pc)[k])

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    script->pc = AFTER_STRING(pc, size, words);
}

FORCE_INLINE void SetResult(Script *script, Addr value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE int CodeAddress(Script *script, int word)
{
    int offset = script->pc[word];
    return (Addr)(script->base + offset);
}

FORCE_INLINE void GetMarkerDistance(Script *script, int *&fromId, int *&toId)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &fromId, &toId);
    void *from = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *fromId);
    void *to = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *toId);
    if (from && to)
        SetResult(script, NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), from, to));
}

FORCE_INLINE void UpdateVisibilityAtActor(Script *script, int *&kind, Vec3A &position)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &kind);
    Actor *actor = Actor_FindByKind(*kind);
    if (actor) {
        Actor_GetPos(actor, &position);
        BgField_UpdateCurrentVisibility(&position);
    }
}

FORCE_INLINE void SetLightDirection(Script *script)
{
    BgLight *light = BgField_GetLight();
    if (light) {
        light->direction.x = F(1);
        light->direction.y = F(2);
        light->direction.z = F(3);
    }
    script->pc += 4;
}

FORCE_INLINE void SetLightPosition(Script *script)
{
    BgLight *light = BgField_GetLight();
    if (light) {
        light->position.x = F(1);
        light->position.y = F(2);
        light->position.z = F(3);
    }
    script->pc += 4;
}

FORCE_INLINE void PauseMapMotion(Script *script, int *&paused)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &paused);
    BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
    if (models) {
        for (int i = 0; i < 2; i++) {
            if (models[i].flags & BG_MODEL_SHOWN)
                SetMotionPaused(&models[i].model, *paused != 0);
        }
    }
}

FORCE_INLINE void PauseMapUvAnim(Script *script, int *&paused)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &paused);
    BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
    for (int i = 0; i < 2; i++) {
        if (models[i].flags & BG_MODEL_SHOWN)
            SetUvPaused(&models[i].model, *paused != 0);
    }
}

FORCE_INLINE void PauseMapColorAnim(Script *script, int *&paused)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &paused);
    BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
    for (int i = 0; i < 2; i++) {
        if (models[i].flags & BG_MODEL_SHOWN)
            SetColorPaused(&models[i].model, *paused != 0);
    }
}

FORCE_INLINE void PauseMapMaterialAnim(Script *script, int *&paused)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &paused);
    BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
    for (int i = 0; i < 2; i++) {
        if (models[i].flags & BG_MODEL_SHOWN)
            SetMaterialPaused(&models[i].model, *paused != 0);
    }
}

FORCE_INLINE void MoveMarker(Script *script, int *&markerId, int *&targetId)
{
    DesignMarker *target;
    script->pc = Script_ReadOpOperands2(script, script->pc, &markerId, &targetId);
    DesignData *design = (DesignData *)BgField_GetDesign();
    DesignMarker *marker = DesignData_FindMarkerByData(design, *markerId);
    if (marker && (target = DesignData_FindStartMarker(design, *targetId)) != 0) {
        marker->position = target->position;
        AreaShape *areaShape = AreaShape_FindByShape(marker);
        if (areaShape)
            areaShape->owner = 0;
    }
}

FORCE_INLINE void SetModelPaletteAnim(Script *script)
{
    if (BgField_GetMap()) {
        int count = DesignData_GetModelCount((DesignData *)((DungeonMap *)BgField_GetMap())->design);
        REF(FieldModel) *models = (REF(FieldModel) *)((DungeonMap *)BgField_GetMap())->models;
        for (int j = 0; j < count; j++) {
            if (models[j] && models[j]->models && strcmp(models[j]->name, (const char *)(script->pc + 7)) == 0) {
                int *pc = script->pc;
                FieldModel_SetPaletteAnim(models[j], pc[1], pc[2], pc[3], pc[4], pc[5], ((float *)pc)[6]);
                break;
            }
        }
    }
    for (int i = 0; i < FieldAsset_GetPropCount(); i++) {
        char *prop = (char *)FieldAsset_GetProp(i);
        if (prop && strcmp(prop + 4, (const char *)(script->pc + 7)) == 0) {
            int *pc = script->pc;
            FieldAsset_SetPropColor(i, pc[1], pc[2], pc[3], pc[4], pc[5], ((float *)pc)[6]);
            break;
        }
    }
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen(script->str + 0x1C) + 1, 7);
}

FORCE_INLINE void SetPropLoop(Script *script)
{
    for (int i = 0; i < FieldAsset_GetPropCount(); i++) {
        char *prop = (char *)FieldAsset_GetProp(i);
        if (prop && strcmp(prop + 4, (const char *)(script->pc + 2)) == 0)
            FieldAsset_SetPropLoop(i, script->pc[1]);
    }
    SkipStringAt(script, 2);
}

FORCE_INLINE void IsPlayerWalking(Script *script)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    SetResult(script, 0);
    if (actor && g_GameState.pauseMode == 0 && (actor->action == ACTION_WALK || actor->action == ACTION_RUN))
        SetResult(script, 1);
    script->pc += 1;
}

FORCE_INLINE void StartPaletteAnim(Script *script, int *&id)
{
    int *pc = Script_ReadOpOperand(script, script->pc, &id);
    script->pc = pc;
    BgField_StartCurrentPaletteAnim(*id, (Addr)(pc + 5), pc[0], pc[1], pc[2], pc[3], ((float *)pc)[4]);
    SkipStringAt(script, 5);
}

FORCE_INLINE void StartModelFade(Script *script, int *&id, int *&length, float *&from, float *&to)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &id, (int **)&from);
    script->pc = Script_ReadOperand(script, script->pc, (int **)&to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    int model = *id;
    float fromValue = *from;
    float toValue = *to;
    BgField_StartCurrentModelFade(model, *length, fromValue, toValue);
}

FORCE_INLINE void LoadModelTexture(Script *script, int *&slot)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &slot);
    if (ObjFile_FindDataByName((const char *)script->pc, 0, 0) || (g_GameState.flags & GAME_DUNGEON))
        TexBank_Load((char *)script->pc, *slot, 0);
    SkipStringReread(script);
}

FORCE_INLINE void IsEnemyNamed(Script *script)
{
    Actor *actor = Actor_FindByKind(Field_GetEnemyKind());
    SetResult(script, 0);
    if (actor && strcmp(actor->name, (const char *)(script->pc + 1)) == 0)
        SetResult(script, 1);
    int n;
    script->pc = AFTER_STRING(script->pc, n = strlen(script->str + 4) + 1, 1);
}

FORCE_INLINE void SkipNameAt(Script *script, const int *name, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)name) + 1;
    script->pc = AFTER_STRING(pc, size, words);
}

FORCE_INLINE void StartBattleWithNamed(Script *script)
{
    int battleFlags = script->pc[1];
    float angle = F(2);
    int startFlags = script->pc[3];
    int turnLimit = script->pc[4];
    int *name = script->pc + 5;
    script->pc = name;
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    Battle_StartFromField(player, Actor_FindByName((const char *)name), battleFlags, 1, startFlags, turnLimit, angle);
    SkipNameAt(script, name, 0);
}

FORCE_INLINE void StartBattleBetweenNamed(Script *script)
{
    int *name = script->pc + 1;
    Actor *first = Actor_FindByName((const char *)name);
    SkipNameAt(script, name, 1);
    name = script->pc;
    Actor *second = Actor_FindByName((const char *)name);
    SkipNameAt(script, name, 0);
    int turnLimit = script->pc[1];
    script->pc += 1;
    Battle_StartFromField(first, second, 0, 1, 3, turnLimit, 0.0f);
}

FORCE_INLINE void StartBattleWithKind(Script *script)
{
    int kind = script->pc[1];
    int battleFlags = script->pc[2];
    float angle = F(3);
    int startFlags = script->pc[4];
    int turnLimit = script->pc[5];
    script->pc += 6;
    Battle_StartFromField(
        Actor_FindByKind(ACTOR_KIND_PLAYER), Actor_FindByKind(kind), battleFlags, 1, startFlags, turnLimit, angle);
}

// Operands and vectors stay in the case: as locals of the helpers they change the stack order.
int *ScriptOp_FieldScene(Script *script)
{
    int *a;
    int *b;
    int *c;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (!(g_GameState.flags & 0x280000))
            Field_SetArea(*a);
        break;
    case 1:
        Field_Destroy();
        script->pc += 1;
        break;
    case 2:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 3:
        FieldTrigger_SetLeaveScript(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 4:
        FieldTrigger_SetZoneLeaveScript(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 5: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        SkipStringReread(script);
        break;
    }
    case 6:
        script->res2 = Field_IsActive() ? (script->res = FieldTrigger_GetCurrentId()) : (script->res = -1);
        script->pc += 1;
        break;
    case 7:
        if (Field_IsActive())
            AreaShape_LinkObjects();
        script->pc += 1;
        break;
    case 8: {
        Vec3A position;
        position.x = F(1);
        position.y = F(2);
        position.z = F(3);
        BgField_UpdateCurrentVisibility(&position);
        script->pc += 4;
        break;
    }
    case 9:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Field_SetEnabled((unsigned char)(*a != 0), 1);
        break;
    case 10:
        Field_CopyScript(script);
        script->pc += 1;
        break;
    case 11:
        Field_SetPointTable(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (Field_IsActive())
            FieldTrigger_SetScriptValue(*a);
        break;
    case 13:
        script->res2 = Field_IsActive() ? (script->res = FieldTrigger_GetScriptValue()) : (script->res = 0);
        script->pc += 1;
        break;
    case 14:
        Field_SetPointNames(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 15:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BgField_SetCurrentShapeVisible(*a, (Addr)script->pc, (unsigned char)(*b != 0));
        SkipStringAt(script, 0);
        break;
    case 16:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (Field_IsActive())
            BgField_SetCurrentModelFlags(*a, *b);
        break;
    case 17:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 18:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 19:
        GetMarkerDistance(script, a, b);
        break;
    case 20:
        BgField_SetLightBox(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, BgField_GetCurrentModel(*a));
        break;
    case 22:
        StartBattleWithKind(script);
        return 0;
    case 25: {
        Vec3A position;
        UpdateVisibilityAtActor(script, a, position);
        break;
    }
    case 26:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldAsset_CreateProps(*a);
        break;
    case 27:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        FieldAsset_LoadProp((Addr)script->pc, *a, *b, *c);
        SkipStringAt(script, 0);
        break;
    case 28: {
        SetResult(script, 0);
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene) {
            BattleParam *battle = &scene->battle;
            if (battle) {
                switch (battle->outcome) {
                case BATTLE_WON:
                    SetResult(script, 1);
                    break;
                case BATTLE_LOST:
                    SetResult(script, 0);
                    break;
                case BATTLE_ESCAPED:
                    SetResult(script, -1);
                    break;
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 29:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        ScriptOp_FieldSceneStub(script->pc, *a, *b);
        SkipStringAt(script, 0);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        FieldModel_PlayAnim((int *)(void *)FieldAsset_GetProp(*a), *b, *c);
        break;
    case 31:
        SetLightDirection(script);
        break;
    case 32: {
        BgLight *light = BgField_GetLight();
        if (light)
            light->shadowColor = script->pc[1];
        script->pc += 2;
        break;
    }
    case 33: {
        BgLight *light = BgField_GetLight();
        if (light)
            light->enabled = script->pc[1];
        script->pc += 2;
        break;
    }
    case 34:
        SetLightPosition(script);
        break;
    case 35:
        PauseMapMotion(script, a);
        break;
    case 36:
        PauseMapUvAnim(script, a);
        break;
    case 37:
        PauseMapColorAnim(script, a);
        break;
    case 38:
        PauseMapMaterialAnim(script, a);
        break;
    case 39:
        MoveMarker(script, a, b);
        break;
    case 40:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 41:
        Field_ChangeArea(g_GameState.nextArea);
        script->pc += 1;
        break;
    case 42:
        Field_Unload();
        script->pc += 1;
        break;
    case 43:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        break;
    case 44:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Treasure_Open((Addr)script, *a));
        break;
    case 45:
        StartBattleWithNamed(script);
        return 0;
    case 46:
        SetModelPaletteAnim(script);
        break;
    case 47:
        SetPropLoop(script);
        break;
    case 48:
        ScreenFilter_Set(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 49:
        IsPlayerWalking(script);
        break;
    case 50:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 52:
        StartPaletteAnim(script, a);
        break;
    case 54: {
        float *from;
        float *to;
        StartModelFade(script, a, b, from, to);
        break;
    }
    case 55:
        script->pc += 1;
        break;
    case 56:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 57:
        script->pc += 2;
        break;
    case 58:
        LoadModelTexture(script, a);
        break;
    case 59: {
        int *p = script->pc;
        int n = strlen(script->str + 4) + 1;
        script->pc = AFTER_STRING(p, n, 1);
        break;
    }
    case 60:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Field_LoadTexture(*a, (Addr)script->pc));
        SkipStringAt(script, 0);
        break;
    case 61:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 62:
        script->pc += 1;
        break;
    case 63: {
        int *p = script->pc;
        int n = strlen(script->str + 4) + 1;
        script->pc = AFTER_STRING(p, n, 1);
        break;
    }
    case 64:
        script->pc += 1;
        break;
    case 65:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Treasure_OpenByGroup(script, *a));
        break;
    case 80:
        Dialog_Open(CodeAddress(script, 1), 1, 2);
        script->pc += 2;
        break;
    case 81:
        if (!Dialog_StopScript()) {
            g_GameState.flags &= ~GAME_SCREEN_OPEN;
            script->pc += 1;
        }
        return 0;
    case 82:
        SetResult(script, Dialog_GetYesNoResult());
        script->pc += 1;
        break;
    case 83:
        Dialog_OpenMode3(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 84:
        Field_SetScriptTable(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 85:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 86:
        Save_FillMasterMp();
        Save_FillServantHpMp();
        script->pc += 1;
        break;
    case 87:
        StartBattleBetweenNamed(script);
        return 0;
    case 88:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->res2 = Treasure_GiveItem(*a, *b, *c);
        break;
    case 89:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int off = *a;
            Dialog_OpenItem((Addr)(script->base + off), 1, 2);
        }
        break;
    case 90:
        FieldStatus_Add(-1, 0x70, 0, 0);
        FieldStatus_Remove(0x6E);
        script->pc += 1;
        break;
    case 91:
        IsEnemyNamed(script);
        break;
    case 92:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc += 1;
        break;
    case 93:
        Field_Exit();
        break;
    case 94:
        Dialog_OpenMode5(CodeAddress(script, 1), 0);
        script->pc += 2;
        break;
    case 95:
        Dialog_OpenMode5(CodeAddress(script, 1), CodeAddress(script, 2));
        script->pc += 3;
        break;
    case 96:
        Dialog_OpenMode1(CodeAddress(script, 1), 1);
        script->pc += 2;
        break;
    case 97:
        Dialog_OpenMode2(CodeAddress(script, 1), CodeAddress(script, 2), 1);
        script->pc += 3;
        break;
    case 98:
        Dialog_OpenMode4(CodeAddress(script, 1));
        script->pc += 2;
        break;
    case 99:
        Dialog_OpenMode6(CodeAddress(script, 1), 0);
        script->pc += 2;
        break;
    case 100:
        Dialog_OpenMode6(CodeAddress(script, 1), CodeAddress(script, 2));
        script->pc += 3;
        break;
    }
    return script->pc;
}

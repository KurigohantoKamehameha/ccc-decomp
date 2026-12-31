#include "game/addr.h"
#include "game/field_model.h"
#include "game/script_context.h"
#include "game/bg_field_funcs.h"
#include "game/script.h"
#include "game/save.h"
#include "game/field_scene.h"
#include "game/bg_field.h"
#include "game/effect.h"
#include "game/actor_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/save_funcs.h"
#include "game/field_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/area_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/libc_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/field_model_funcs.h"
#include "game/flag_funcs.h"
#include "game/script_op_funcs.h"
#include "game/sound_funcs.h"
#include "game/script_context_globals.h"
#include "game/sound_globals.h"
#include "game/force_inline.h"
#include "game/actor_kinds.h"

#define F(k) (((float *)script->pc)[k])

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void LoadPropCollision(Script *script)
{
    int slot = script->pc[2];
    script->pc += 3;
    FieldAsset_SetCollision((Addr)CollisionData_Load(script->pc, 0), slot);
    SkipString(script);
}

FORCE_INLINE void AttachEffectToNamedActor(Script *script)
{
    int id = script->pc[2];
    int bone = script->pc[4];
    int mode = script->pc[6];
    script->pc += 7;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    Effect *effect = 0;
    if (actor)
        effect = FieldEffect_Attach(actor, id, bone, mode, -1.0f);
    if (effect && (g_ScriptContext.effectFlags & NEXT_EFFECT_TIME))
        effect->time = (float)g_ScriptContext.effectTime;
    g_ScriptContext.effectTime = 0;
    g_ScriptContext.effectFlags &= ~NEXT_EFFECT_TIME;
    SkipString(script);
}

FORCE_INLINE void ShowMapModel(Script *script)
{
    int index = script->pc[2];
    int visible = script->pc[4];
    BgField *bgField = (BgField *)BgField_Get();
    if (bgField) {
        if (visible)
            BgField_ShowModel(bgField, index);
        else
            BgField_HideModel(bgField, index);
    }
    script->pc += 5;
}

FORCE_INLINE void ChangeModelMotion(Script *script)
{
    int index = script->pc[2];
    BgField *bgField;
    script->pc += 3;
    int *name = script->pc;
    if (name && (bgField = (BgField *)BgField_Get()))
        BgField_ChangeModelMotion(bgField, index, (Addr)name);
    SkipString(script);
}

FORCE_INLINE void ChangeModelTexAnim(Script *script)
{
    int index = script->pc[2];
    BgField *bgField;
    script->pc += 3;
    int *name = script->pc;
    if (name && (bgField = (BgField *)BgField_Get()))
        BgField_ChangeModelTexAnim(bgField, index, (UAddr)name);
    SkipString(script);
}

FORCE_INLINE void GetPadToggle(Script *script)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene)
        SetResult(script, scene->padToggle);
    script->pc += 1;
}

FORCE_INLINE void RunTrapEnterSub(Script *script)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    BgField *bgField = (BgField *)BgField_Get();
    if (scene && bgField) {
        Script *fieldScript = &scene->script;
        if (fieldScript) {
            int id = bgField->trapEnterSub;
            if (id != -1) {
                bgField->scriptCode = fieldScript->pc;
                Script_PrepareSub(fieldScript, id);
                fieldScript->pc = Script_RunAt(fieldScript, fieldScript->pc);
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SetNoFootsteps(Script *script)
{
    int on = script->pc[1];
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        if (on)
            scene->flags |= FIELD_NO_FOOTSTEPS;
        else
            *(unsigned int *)((char *)scene + 0x48) = scene->flags & ~FIELD_NO_FOOTSTEPS;
    }
    script->pc += 2;
}

FORCE_INLINE void DarkenMap(Script *script)
{
    int dark = script->pc[1];
    BgField *bgField = (BgField *)BgField_Get();
    if (bgField) {
        if (dark)
            BgField_StartDarken(bgField, 0);
        else
            BgField_StartBrighten(bgField, 0);
    }
    script->pc += 2;
}

FORCE_INLINE void SetFieldFlag(Script *script, int flag)
{
    int on = script->pc[1];
    if (BgField_Get()) {
        if (on == 0)
            Field_ClearFlag(flag);
        else
            Field_SetFlag(flag);
    }
    script->pc += 2;
}

FORCE_INLINE void RequestAreaWithFade(
    Script *script, int *&area, int *&entrance, int *&white, int *&outFrames, int *&inFrames)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &area, &entrance);
    script->pc = Script_ReadOperand(script, script->pc, &white);
    script->pc = Script_ReadOperand(script, script->pc, &outFrames);
    script->pc = Script_ReadOperand(script, script->pc, &inFrames);
    Field_RequestArea(*area, *entrance);
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        scene->fadeOutFrames = *outFrames;
        scene->fadeInFrames = *inFrames;
        scene->whiteFade = *white;
    }
}

FORCE_INLINE void RunTrapLeaveSub(Script *script)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    BgField *bgField = (BgField *)BgField_Get();
    if (scene && bgField) {
        Script *fieldScript = &scene->script;
        if (fieldScript) {
            int id = bgField->trapLeaveSub;
            if (id != -1) {
                bgField->scriptCode = fieldScript->pc;
                Script_PrepareSub(fieldScript, id);
                Script_RunAt(fieldScript, fieldScript->pc);
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void AttachEffectInRange(Script *script)
{
    int id = script->pc[2];
    int bone = script->pc[4];
    int mode = script->pc[6];
    float range = F(8);
    script->pc += 9;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        FieldEffect_Attach(actor, id, bone, mode, range);
    SkipString(script);
}

int *ScriptOp_Field(Script *script)
{
    int *a;
    int *b;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Field_SetArea(*a);
        break;
    case 1:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 2:
        SetResult(script, g_GameState.area);
        script->pc += 1;
        break;
    case 3:
        Field_SetArea(g_GameState.startArea);
        script->pc += 1;
        break;
    case 4:
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        script->pc += 2;
        break;
    case 5:
        if (g_ScriptContext.actor)
            BgField_CheckTraps((Addr)g_ScriptContext.actor);
        script->pc += 1;
        break;
    case 6: {
        Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
        if (player)
            Actor_EnterTriggerZone(player);
        script->pc += 1;
        break;
    }
    case 7: {
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene)
            FieldScene_ResetCamera(scene);
        script->pc += 1;
        break;
    }
    case 8:
        FieldAsset_Create(script->pc[2]);
        script->pc += 3;
        break;
    case 9:
        FieldAsset_Destroy();
        script->pc += 1;
        break;
    case 10: {
        int flags = script->pc[4];
        int count = script->pc[2];
        int slot = script->pc[6];
        script->pc += 7;
        FieldAsset_SetModel((Addr)FieldModel_New((char *)script->pc, count, (short)flags, 0, 1.0f), slot);
        SkipString(script);
        break;
    }
    case 11:
        LoadPropCollision(script);
        break;
    case 12:
        break;
    case 13: {
        FieldModel *model = (FieldModel *)FieldAsset_GetModel(script->pc[2]);
        if (model)
            PaletteAnim_Update(&model->paletteAnim);
        script->pc += 3;
        break;
    }
    case 14: {
        FieldModel *model = (FieldModel *)FieldAsset_GetModel(script->pc[2]);
        if (model)
            PaletteAnim_Apply(&model->paletteAnim);
        script->pc += 3;
        break;
    }
    case 15: {
        FieldModel *model = (FieldModel *)FieldAsset_GetModel(script->pc[2]);
        if (model)
            PaletteAnim_Restore(&model->paletteAnim);
        script->pc += 3;
        break;
    }
    case 16:
        AttachEffectToNamedActor(script);
        break;
    case 17:
        BgField_SetCurrentModelScroll(script->pc[2], F(4));
        script->pc += 5;
        break;
    case 18:
        Field_ShowObjectiveBriefly();
        script->pc += 1;
        break;
    case 19:
        Field_HideObjective();
        script->pc += 1;
        break;
    case 20:
        script->pc += 1;
        break;
    case 21:
        script->pc += 1;
        break;
    case 22: {
        int offset = script->pc[2];
        int id = Save_SelectByPlayer(*(int *)(script->base + offset));
        if (Sound_IsVoicePlaying((Sound *)g_Sound, id))
            return 0;
        script->pc += 3;
        break;
    }
    case 23: {
        int offset = script->pc[2];
        int id = Save_SelectByPlayer(*(int *)(script->base + offset));
        if (!Sound_IsVoicePlaying((Sound *)g_Sound, id))
            return 0;
        script->pc += 3;
        break;
    }
    case 24:
        BgField_PlayAllCurrentModels(script->pc[2] != 0);
        script->pc += 3;
        break;
    case 25:
        BgField_PlayCurrentModel(script->pc[2], script->pc[4] != 0);
        script->pc += 5;
        break;
    case 26:
        BgField_SetCurrentModelsLoop(script->pc[2] != 0);
        script->pc += 3;
        break;
    case 27:
        BgField_SetCurrentModelLoop(script->pc[2], script->pc[4] != 0);
        script->pc += 5;
        break;
    case 28:
        BgField_SetCurrentModelFrame(script->pc[2], script->pc[4]);
        script->pc += 5;
        break;
    case 29:
        BgField_StartCurrentPaletteFade(script->pc[2], script->pc[4], script->pc[6]);
        script->pc += 7;
        break;
    case 30:
        Field_SetFlag(FIELD_CONTROLS_ENABLED);
        script->pc += 1;
        break;
    case 31:
        SetResult(script, Field_HasFlag(FIELD_CONTROLS_ENABLED));
        script->pc += 1;
        break;
    case 32:
        ShowMapModel(script);
        break;
    case 33:
        ChangeModelMotion(script);
        break;
    case 34:
        ChangeModelTexAnim(script);
        break;
    case 35:
        FieldUi_Show();
        script->pc += 1;
        break;
    case 36:
        FieldUi_Enable();
        script->pc += 1;
        break;
    case 37:
        FieldUi_Disable(0);
        script->pc += 1;
        break;
    case 38: {
        int visible = script->pc[1];
        if (BgField_Get())
            BgField_SetVisible((BgField *)BgField_Get(), visible);
        script->pc += 2;
        break;
    }
    case 39:
        GetPadToggle(script);
        break;
    case 40: {
        int sub = script->pc[1];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField)
            BgField_SetTrapEnterSub(bgField, sub);
        script->pc += 2;
        break;
    }
    case 41:
        RunTrapEnterSub(script);
        break;
    case 42: {
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene)
            FieldScene_ClearPadToggle(scene);
        script->pc += 1;
        break;
    }
    case 43: {
        int enabled = script->pc[1];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField)
            BgField_SetTrapsEnabled(bgField, (unsigned char)(enabled != 0));
        script->pc += 2;
        break;
    }
    case 44:
        SetNoFootsteps(script);
        break;
    case 45:
        DarkenMap(script);
        break;
    case 46:
        SetFieldFlag(script, FIELD_NO_TOUCH_BATTLES);
        break;
    case 47:
        SetFieldFlag(script, FIELD_NO_OBJECT_COLLISION);
        break;
    case 48:
        FieldEffect_Add(EffectSystem_Create(0x22C300B, 1));
        script->pc += 1;
        break;
    case 49:
        Area_SpawnEffect(g_GameState.area);
        script->pc += 1;
        break;
    case 50: {
        int *area;
        int *entrance;
        int *white;
        int *outFrames;
        int *inFrames;
        RequestAreaWithFade(script, area, entrance, white, outFrames, inFrames);
        break;
    }
    case 51:
        Field_ReleaseMapResources();
        Field_ReleaseSubMapPak();
        Field_RequestSubMapPak(BgField_GetId(), -1, -1);
        script->pc += 1;
        break;
    case 52:
        if (!Field_IsSubMapPakReady())
            return 0;
        Field_LoadMapTextures(BgField_GetId());
        script->pc += 1;
        break;
    case 53:
        Field_StartFadeIn();
        script->pc += 1;
        break;
    case 54:
        if (!Field_UpdateFade())
            return 0;
        script->pc += 1;
        break;
    case 55:
        if (!Field_HasNoFade())
            return 0;
        script->pc += 1;
        break;
    case 56:
        script->res2 = FieldTrap_IsPoisonOn() ? (script->res = 1) : (script->res = 0);
        script->pc += 1;
        break;
    case 57:
        if (script->pc[1] == 0)
            Field_SetScriptFlag(0);
        else
            Field_SetScriptFlag(1);
        script->pc += 2;
        break;
    case 58:
        script->res2 = Field_GetScriptFlag() ? (script->res = 1) : (script->res = 0);
        script->pc += 1;
        break;
    case 59:
        Field_ClearFade();
        script->pc += 1;
        break;
    case 60: {
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene)
            scene->subScript = script->pc[1];
        script->pc += 2;
        break;
    }
    case 61: {
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField)
            BgField_SetTrapLeaveSub(bgField, script->pc[1]);
        script->pc += 2;
        break;
    }
    case 62:
        RunTrapLeaveSub(script);
        break;
    case 63: {
        FieldScene *scene = (FieldScene *)Field_Get();
        Script *fieldScript;
        if (scene && (fieldScript = &scene->script)) {
            if (fieldScript->pc) {
                SetResult(script, 0);
                return 0;
            }
            BgField *bgField = (BgField *)BgField_Get();
            if (bgField)
                fieldScript->pc = (int *)bgField->scriptCode;
            SetResult(script, 1);
            script->pc += 1;
        }
        break;
    }
    case 64:
        script->res2 = FieldTrap_IsStunOn() ? (script->res = 1) : (script->res = 0);
        script->pc += 1;
        break;
    case 65:
        Flag_Set(0xB6, 0);
        script->pc += 1;
        break;
    case 66:
        Flag_Set(0xB6, 1);
        script->pc += 1;
        break;
    case 67:
        Flag_Set(0x11DA, 1);
        script->pc += 1;
        break;
    case 68:
        Flag_Set(0x11DA, 0);
        script->pc += 1;
        break;
    case 69:
        AttachEffectInRange(script);
        break;
    }
    return script->pc;
}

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

extern "C" {
int *ScriptOp_Field(Script *script)
{
    int *a;
    int *b;
    int result;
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
        result = g_GameState.area;
        script->res = result;
        script->res2 = result;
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
        if (((int)g_ScriptContext.actor))
            BgField_CheckTraps(((int)g_ScriptContext.actor));
        script->pc = script->pc + 1;
        break;
    case 6: {
        void *o = Actor_FindByKind(0);
        if (o)
            Actor_EnterTriggerZone((Actor *)o);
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
        int x = script->pc[4];
        int y = script->pc[2];
        int z = script->pc[6];
        script->pc += 7;
        FieldAsset_SetModel((int)FieldModel_New((char *)script->pc, y, (short)x, 0, 1.0f), z);
        SkipString(script);
        break;
    }
    case 11: {
        int y = script->pc[2];
        script->pc += 3;
        FieldAsset_SetCollision((int)CollisionData_Load(script->pc, 0), y);
        SkipString(script);
        break;
    }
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
    case 16: {
        int x = script->pc[2];
        int y = script->pc[4];
        int z = script->pc[6];
        void *actor;
        Effect *effect;
        script->pc += 7;
        actor = Actor_FindByName((const char *)script->pc);
        effect = 0;
        if (actor)
            effect = FieldEffect_Attach((Actor *)actor, x, y, z, -1.0f);
        if (effect && (g_ScriptContext.effectFlags & 0x20))
            effect->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~0x20;
        SkipString(script);
        break;
    }
    case 17:
        BgField_SetCurrentModelScroll(script->pc[2], ((float *)script->pc)[4]);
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
    }
        script->pc += 3;
        break;
    case 23: {
        int offset = script->pc[2];
        int id = Save_SelectByPlayer(*(int *)(script->base + offset));
        if (!Sound_IsVoicePlaying((Sound *)g_Sound, id))
            return 0;
    }
        script->pc += 3;
        break;
    case 24:
        BgField_PlayAllCurrentModels((unsigned char)(script->pc[2] != 0));
        script->pc += 3;
        break;
    case 25:
        BgField_PlayCurrentModel(script->pc[2], (unsigned char)(script->pc[4] != 0));
        script->pc += 5;
        break;
    case 26:
        BgField_SetCurrentModelsVisible((unsigned char)(script->pc[2] != 0));
        script->pc += 3;
        break;
    case 27:
        BgField_SetCurrentModelFlag145(script->pc[2], (unsigned char)(script->pc[4] != 0));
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
        Field_SetFlag(1);
        script->pc += 1;
        break;
    case 31:
        result = Field_HasFlag(1);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 32: {
        int v = script->pc[2];
        int w = script->pc[4];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField) {
            if (w)
                BgField_ShowModel(bgField, v);
            else
                BgField_HideModel(bgField, v);
        }
        script->pc += 5;
        break;
    }
    case 33: {
        int v = script->pc[2];
        int *name;
        BgField *bgField;
        script->pc += 3;
        name = script->pc;
        if (name && (bgField = (BgField *)BgField_Get()) != 0)
            BgField_ChangeModelMotion(bgField, v, (int)name);
        SkipString(script);
        break;
    }
    case 34: {
        int v = script->pc[2];
        int *name;
        BgField *bgField;
        script->pc += 3;
        name = script->pc;
        if (name && (bgField = (BgField *)BgField_Get()) != 0)
            BgField_ChangeModelTexAnim(bgField, v, (unsigned int)name);
        SkipString(script);
        break;
    }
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
        int v = script->pc[1];
        if (BgField_Get())
            BgField_SetVisible((BgField *)BgField_Get(), v);
        script->pc += 2;
        break;
    }
    case 39: {
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene) {
            result = scene->padToggle;
            script->res = result;
            script->res2 = result;
        }
        script->pc += 1;
        break;
    }
    case 40: {
        int v = script->pc[1];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField)
            BgField_SetTrapEnterSub(bgField, v);
        script->pc += 2;
        break;
    }
    case 41: {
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
        break;
    }
    case 42: {
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene)
            FieldScene_ClearPadToggle(scene);
        script->pc += 1;
        break;
    }
    case 43: {
        int v = script->pc[1];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField)
            BgField_SetTrapsEnabled(bgField, (unsigned char)(v != 0));
        script->pc += 2;
        break;
    }
    case 44: {
        int v = script->pc[1];
        FieldScene *scene = (FieldScene *)Field_Get();
        if (scene) {
            if (v)
                scene->flags |= 0x4000000;
            else
                *(unsigned int *)((char *)scene + 0x48) = scene->flags & ~0x4000000;
        }
        script->pc += 2;
        break;
    }
    case 45: {
        int v = script->pc[1];
        BgField *bgField = (BgField *)BgField_Get();
        if (bgField) {
            if (v)
                BgField_StartDarken(bgField, 0);
            else
                BgField_StartBrighten(bgField, 0);
        }
        script->pc += 2;
        break;
    }
    case 46: {
        int v = script->pc[1];
        if (BgField_Get()) {
            if (v == 0)
                Field_ClearFlag(0x8000000);
            else
                Field_SetFlag(0x8000000);
        }
        script->pc += 2;
        break;
    }
    case 47: {
        int v = script->pc[1];
        if (BgField_Get()) {
            if (v == 0)
                Field_ClearFlag(0x10000000);
            else
                Field_SetFlag(0x10000000);
        }
        script->pc += 2;
        break;
    }
    case 48:
        FieldEffect_Add(EffectSystem_Create(0x22C300B, 1));
        script->pc += 1;
        break;
    case 49:
        Area_SpawnEffect(g_GameState.area);
        script->pc += 1;
        break;
    case 50: {
        FieldScene *scene;
        int *p1;
        int *p2;
        int *p3;
        int *p4;
        int *p5;
        script->pc = Script_ReadOpOperands2(script, script->pc, &p1, &p2);
        script->pc = Script_ReadOperand(script, script->pc, &p3);
        script->pc = Script_ReadOperand(script, script->pc, &p4);
        script->pc = Script_ReadOperand(script, script->pc, &p5);
        Field_RequestArea(*p1, *p2);
        scene = (FieldScene *)Field_Get();
        if (scene) {
            scene->fadeOutFrames = *p4;
            scene->fadeInFrames = *p5;
            scene->whiteFade = *p3;
        }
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
    case 62: {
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
        break;
    }
    case 63: {
        FieldScene *scene = (FieldScene *)Field_Get();
        Script *fieldScript;
        if (scene && (fieldScript = &scene->script) != 0) {
            BgField *bgField;
            if (fieldScript->pc) {
                script->res = 0;
                script->res2 = 0;
                return 0;
            }
            bgField = (BgField *)BgField_Get();
            if (bgField)
                fieldScript->pc = (int *)bgField->scriptCode;
            script->res = 1;
            script->res2 = 1;
            script->pc += 1;
        }
        break;
    }
    case 64:
        script->res2 = FieldTrap_IsStanOn() ? (script->res = 1) : (script->res = 0);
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
    case 69: {
        int x = script->pc[2];
        int y = script->pc[4];
        int z = script->pc[6];
        float fv = ((float *)script->pc)[8];
        void *actor;
        script->pc += 9;
        actor = Actor_FindByName((const char *)script->pc);
        if (actor)
            FieldEffect_Attach((Actor *)actor, x, y, z, fv);
        SkipString(script);
        break;
    }
    }
    return script->pc;
}
}

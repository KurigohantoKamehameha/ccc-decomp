#include "game/field_map.h"
#include "game/script.h"
#include "game/battle.h"
#include "game/battle_field_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/game_camera_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/hougu_field_funcs.h"
#include "game/libc_funcs.h"
#include "game/script_op_funcs.h"
#include "game/sound_funcs.h"
#include "game/camera_globals.h"

extern "C" {
int *ScriptOp_Battle(Script *script)
{
    int *a;
    int *c;
    unsigned char flags[4];
    int result;
    Battle *battle = Battle_Get();
    if (!battle)
        return script->pc;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        result = Battle_Load((BattleView *)battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 1:
        result = Battle_BeginVsPhase(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 3:
        result = Battle_UpdateCmdInput(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 4:
        result = Battle_UpdateAction(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 5:
        result = Battle_UpdateDownPhase(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 6:
        result = Battle_BeginPhase7(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 7:
        result = Battle_UpdateResultPhase(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 10:
        Battle_SetupTurn((BattleView *)battle);
        script->pc += 1;
        break;
    case 11:
        Battle_StartAction(battle);
        script->pc += 1;
        break;
    case 14:
        Battle_StartResult(battle);
        script->pc += 1;
        break;
    case 15:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Battle_BeginPhase2(battle, (unsigned char)(*a != 0));
        script->res = result;
        script->res2 = result;
        break;
    case 16:
        result = Battle_BeginPhase3(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 17:
        script->res = 1;
        script->res2 = 1;
        script->pc += 1;
        break;
    case 18:
        script->res = 1;
        script->res2 = 1;
        script->pc += 1;
        break;
    case 19:
        Battle_StartApproach(battle);
        script->pc += 1;
        break;
    case 20:
        Battle_ResetToStart(battle);
        script->pc += 1;
        break;
    case 21:
        Battle_PlaceForTurn(battle);
        script->pc += 1;
        break;
    case 22:
        Battle_FinishApproach(battle);
        script->pc += 1;
        break;
    case 23:
        Battle_StartReturn(battle);
        script->pc += 1;
        break;
    case 24:
        result = Battle_SetReturnSpeed(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 25:
        result = Battle_UpdateReturn(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 26:
        result = Battle_IsMainPair(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 27:
        result = Battle_HasDeadUnit(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 28:
        Battle_TickEffects(battle);
        script->pc += 1;
        break;
    case 29:
        if (Battle_ShowTickResults(battle) == 0)
            return 0;
        script->pc += 1;
        break;
    case 30:
        BattleHud_RequestVs(battle->hud);
        script->pc += 1;
        break;
    case 31:
        if (BattleHud_LoadVs(battle->hud) == 0)
            return 0;
        script->pc += 1;
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleHud_PlayVs(battle->hud, (*a));
        break;
    case 33:
        if (BattleHud_IsVsDone(battle->hud) == 0)
            return 0;
        script->pc += 1;
        break;
    case 34:
        BattleHud_ReleaseVs(battle->hud);
        script->pc += 1;
        break;
    case 35: {
        int one = 1;
        if (Sound_GetAt3State(one) == 1)
            return 0;
    }
        script->pc += 1;
        break;
    case 36:
        if (Sound_GetAt3State(1) != 0)
            return 0;
        script->pc += 1;
        break;
    case 37:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        Battle_PlayVoice(battle, (*a), (*c));
        break;
    case 38:
        if (Battle_IsVoicePlaying(battle) != 0)
            return 0;
        script->pc += 1;
        break;
    case 39:
        result = Battle_IsPlayerHouguDone(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 40:
        result = Battle_PlayerCanUseHougu(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 41:
        Battle_StartPlayerHougu((signed char *)battle);
        script->pc += 1;
        break;
    case 42:
        script->res = 0;
        script->res2 = 0;
        script->pc += 1;
        break;
    case 43:
        script->pc += 1;
        break;
    case 44:
        script->res = 0;
        script->res2 = 0;
        script->pc += 1;
        break;
    case 45:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int v = battle->turn;
            script->res2 = (*a == v) ? (script->res = 1) : (script->res = 0);
        }
        break;
    case 46:
        script->pc += 1;
        break;
    case 47:
        result = Battle_IsKind27LastTurn(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 48:
        Battle_StartFoeHougu(battle);
        script->pc += 1;
        break;
    case 49:
        result = Battle_UpdateFoeAction(battle);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 50:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Battle_PlayStartVoice(battle, (*a));
        break;
    case 51:
        if (Battle_IsStartVoicePlaying(battle) != 0)
            return 0;
        script->pc += 1;
        break;
    case 52:
        Battle_StopVoice(battle);
        script->pc += 1;
        break;
    case 60:
        Battle_StartEffectLoad(battle);
        script->pc += 1;
        break;
    case 61:
        if (Battle_IsEffectLoadDone(battle) != 1)
            return 0;
        script->pc += 1;
        break;
    case 90:
        Battle_RequestDelete(battle);
        script->pc += 1;
        break;
    case 91:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a > 0) {
            battle->freezeFrames = *a;
            battle->timeFlags |= 1;
        }
        break;
    case 92:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a >= 0) {
            GameCamera_SetMode((GameCamera *)g_Camera, 7, 0);
            GameCamera_StartShot((GameCamera *)g_Camera, *a);
        }
        break;
    case 100:
        Battle_SetCameraPoint(battle, script->pc[1], script->pc[2], ((float *)script->pc)[3], ((float *)script->pc)[4],
            (float)script->pc[5]);
        script->pc += 6;
        break;
    case 101:
        Battle_SetCameraAngles(battle, ((float *)script->pc)[1], ((float *)script->pc)[2], ((float *)script->pc)[3],
            ((float *)script->pc)[4]);
        script->pc += 5;
        break;
    case 102:
        Battle_PlaceCamera(battle);
        script->pc += 1;
        break;
    case 103:
        Battle_SetCameraPoint(battle, script->pc[1], script->pc[2], ((float *)script->pc)[3], ((float *)script->pc)[4],
            (float)script->pc[5]);
        script->pc += 6;
        break;
    case 104:
        Battle_SetCameraAngles(battle, ((float *)script->pc)[1], ((float *)script->pc)[2], ((float *)script->pc)[3],
            ((float *)script->pc)[4]);
        script->pc += 5;
        break;
    case 105:
        Battle_PlaceNextCamera(battle);
        script->pc += 1;
        break;
    case 106: {
        int i;
        int *p = script->pc;
        for (i = 0; i < 4; i++) {
            p++;
            flags[i] = *p != 0;
        }
        Battle_ShowUnits(battle, flags);
        script->pc += 5;
    } break;
    case 112: {
        int i = script->pc[1];
        int arg = script->pc[2];
        void *unit;
        if (i < 0 || i > 3)
            unit = 0;
        else {
            void **t = (void **)battle->units;
            t += i;
            unit = *t;
        }
        if (unit)
            BattleUnit_StartAction((BattleUnit *)unit, arg);
        script->pc += 3;
    } break;
    case 113:
        if (ScreenBreak_IsDone() == 0)
            return 0;
        script->pc += 1;
        break;
    case 114:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 115:
        result = Battle_IsAutoBattle();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 116: {
        script->res2 = (script->pc[1] == battle->vsType) ? (script->res = 1) : (script->res = 0);
    }
        script->pc += 2;
        break;
    case 117:
        script->pc += 1;
        break;
    case 118:
        script->pc += 1;
        break;
    case 119:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 120:
        Battle_SaveClip(battle);
        script->pc += 1;
        break;
    case 121:
        Battle_RestoreClip(battle);
        script->pc += 1;
        break;
    case 150:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        {
            FieldMap *map = (FieldMap *)BattleEffect_GetField(BattleEffect_GetFieldSlot());
            if (map)
                map->models[*a].flags = *c;
        }
        break;
    case 151:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        {
            FieldMap *map = (FieldMap *)BattleEffect_GetField(BattleEffect_GetFieldSlot());
            if (map)
                map->models[*a].flags |= *c;
        }
        break;
    case 152:
        break;
    case 153:
        break;
    case 154:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        BattleField_ShowShape(*a, (unsigned int)script->pc, *c != 0);
        SkipString(script);
        break;
    case 155:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        HouguField_ShowShape(*a, (unsigned int)script->pc, *c != 0);
        SkipString(script);
        break;
    }
    return script->pc;
}
}

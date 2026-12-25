#include "game/script.h"
#include "game/battle.h"
#include "game/battle_field_funcs.h"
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
int Battle_UpdateCmdInput(...);
int Battle_SetupTurn(...);
int Battle_UpdateAction(...);
int Battle_StartAction(...);
int Battle_HasDeadUnit(...);
int Battle_TickEffects(...);
int Battle_ShowTickResults(...);
int Battle_IsAutoBattle(...);
int Battle_StartEffectLoad(...);
int Battle_IsEffectLoadDone(...);
int Battle_BeginVsPhase(...);
int Battle_BeginPhase2(Battle *, unsigned char);
int Battle_BeginPhase3(...);
int Battle_UpdateDownPhase(...);
int Battle_BeginPhase7(...);
int Battle_UpdateResultPhase(...);
int Battle_IsMainPair(...);
int Battle_IsPlayerHouguDone(...);
int Battle_PlayerCanUseHougu(...);
int Battle_IsKind27LastTurn(...);
int Battle_UpdateFoeAction(...);
int Battle_StartApproach(...);
int Battle_ResetToStart(...);
int Battle_PlaceForTurn(...);
int Battle_FinishApproach(...);
int Battle_StartReturn(...);
int Battle_SetReturnSpeed(...);
int Battle_UpdateReturn(...);
int Battle_StartPlayerHougu(...);
int Battle_StartFoeHougu(...);
int Battle_RequestDelete(...);
int Battle_PlaceCamera(...);
int Battle_PlaceNextCamera(...);
int Battle_ShowUnits(...);
int Battle_PlayVoice(...);
int Battle_IsVoicePlaying(...);
int Battle_IsStartVoicePlaying(...);
int Battle_StopVoice(...);
int Battle_SaveClip(...);
int Battle_RestoreClip(...);
int Battle_Load(...);
int Battle_StartResult(...);
int Battle_PlayStartVoice(...);
int BattleHud_RequestVs(...);
int BattleHud_ReleaseVs(...);
int BattleHud_IsVsDone(...);
int BattleHud_PlayVs(...);
int BattleHud_LoadVs(...);
void Battle_SetCameraPoint(Battle *b, int x, int y, float f, float g, float h);
void Battle_SetCameraAngles(Battle *b, float f, float g, float h, float i);
extern "C" Battle *Battle_Get(void);

int *ScriptOp_Battle(Script *script)
{
    int *a;
    int *c;
    unsigned char flags[4];
    int r;
    Battle *b = Battle_Get();
    if (!b)
        return script->pc;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        r = Battle_Load(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 1:
        r = Battle_BeginVsPhase(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 3:
        r = Battle_UpdateCmdInput(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 4:
        r = Battle_UpdateAction(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 5:
        r = Battle_UpdateDownPhase(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 6:
        r = Battle_BeginPhase7(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 7:
        r = Battle_UpdateResultPhase(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 10:
        Battle_SetupTurn(b);
        script->pc += 1;
        break;
    case 11:
        Battle_StartAction(b);
        script->pc += 1;
        break;
    case 14:
        Battle_StartResult(b);
        script->pc += 1;
        break;
    case 15:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Battle_BeginPhase2(b, *a != 0);
        script->res = r;
        script->res2 = r;
        break;
    case 16:
        r = Battle_BeginPhase3(b);
        script->res = r;
        script->res2 = r;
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
        Battle_StartApproach(b);
        script->pc += 1;
        break;
    case 20:
        Battle_ResetToStart(b);
        script->pc += 1;
        break;
    case 21:
        Battle_PlaceForTurn(b);
        script->pc += 1;
        break;
    case 22:
        Battle_FinishApproach(b);
        script->pc += 1;
        break;
    case 23:
        Battle_StartReturn(b);
        script->pc += 1;
        break;
    case 24:
        r = Battle_SetReturnSpeed(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 25:
        r = Battle_UpdateReturn(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 26:
        r = Battle_IsMainPair(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 27:
        r = Battle_HasDeadUnit(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 28:
        Battle_TickEffects(b);
        script->pc += 1;
        break;
    case 29:
        if (Battle_ShowTickResults(b) == 0)
            return 0;
        script->pc += 1;
        break;
    case 30:
        BattleHud_RequestVs(b->hud);
        script->pc += 1;
        break;
    case 31:
        if (BattleHud_LoadVs(b->hud) == 0)
            return 0;
        script->pc += 1;
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleHud_PlayVs(b->hud, *a);
        break;
    case 33:
        if (BattleHud_IsVsDone(b->hud) == 0)
            return 0;
        script->pc += 1;
        break;
    case 34:
        BattleHud_ReleaseVs(b->hud);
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
        Battle_PlayVoice(b, *a, *c);
        break;
    case 38:
        if (Battle_IsVoicePlaying(b) != 0)
            return 0;
        script->pc += 1;
        break;
    case 39:
        r = Battle_IsPlayerHouguDone(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 40:
        r = Battle_PlayerCanUseHougu(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 41:
        Battle_StartPlayerHougu(b);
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
            int v = b->turn;
            script->res2 = (*a == v) ? (script->res = 1) : (script->res = 0);
        }
        break;
    case 46:
        script->pc += 1;
        break;
    case 47:
        r = Battle_IsKind27LastTurn(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 48:
        Battle_StartFoeHougu(b);
        script->pc += 1;
        break;
    case 49:
        r = Battle_UpdateFoeAction(b);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 50:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Battle_PlayStartVoice(b, *a);
        break;
    case 51:
        if (Battle_IsStartVoicePlaying(b) != 0)
            return 0;
        script->pc += 1;
        break;
    case 52:
        Battle_StopVoice(b);
        script->pc += 1;
        break;
    case 60:
        Battle_StartEffectLoad(b);
        script->pc += 1;
        break;
    case 61:
        if (Battle_IsEffectLoadDone(b) != 1)
            return 0;
        script->pc += 1;
        break;
    case 90:
        Battle_RequestDelete(b);
        script->pc += 1;
        break;
    case 91:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a > 0) {
            b->freezeFrames = *a;
            b->timeFlags |= 1;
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
        Battle_SetCameraPoint(
            b, script->pc[1], script->pc[2], ((float *)script->pc)[3], ((float *)script->pc)[4], (float)script->pc[5]);
        script->pc += 6;
        break;
    case 101:
        Battle_SetCameraAngles(
            b, ((float *)script->pc)[1], ((float *)script->pc)[2], ((float *)script->pc)[3], ((float *)script->pc)[4]);
        script->pc += 5;
        break;
    case 102:
        Battle_PlaceCamera(b);
        script->pc += 1;
        break;
    case 103:
        Battle_SetCameraPoint(
            b, script->pc[1], script->pc[2], ((float *)script->pc)[3], ((float *)script->pc)[4], (float)script->pc[5]);
        script->pc += 6;
        break;
    case 104:
        Battle_SetCameraAngles(
            b, ((float *)script->pc)[1], ((float *)script->pc)[2], ((float *)script->pc)[3], ((float *)script->pc)[4]);
        script->pc += 5;
        break;
    case 105:
        Battle_PlaceNextCamera(b);
        script->pc += 1;
        break;
    case 106: {
        int i;
        int *p = script->pc;
        for (i = 0; i < 4; i++) {
            p++;
            flags[i] = *p != 0;
        }
        Battle_ShowUnits(b, flags);
        script->pc += 5;
    } break;
    case 112: {
        int i = script->pc[1];
        int arg = script->pc[2];
        void *u;
        if (i < 0 || i > 3)
            u = 0;
        else {
            void **t = (void **)b->units;
            t += i;
            u = *t;
        }
        if (u)
            BattleUnit_StartAction((BattleUnit *)u, arg);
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
        r = Battle_IsAutoBattle();
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 116: {
        script->res2 = (script->pc[1] == b->vsType) ? (script->res = 1) : (script->res = 0);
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
        Battle_SaveClip(b);
        script->pc += 1;
        break;
    case 121:
        Battle_RestoreClip(b);
        script->pc += 1;
        break;
    case 150:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        {
            int **t = (int **)BattleEffect_GetField(BattleEffect_GetFieldSlot());
            if (t)
                *(int *)((char *)*t + *a * 0x6C0) = *c;
        }
        break;
    case 151:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &c);
        {
            int **t = (int **)BattleEffect_GetField(BattleEffect_GetFieldSlot());
            if (t)
                *(int *)((char *)*t + *a * 0x6C0) |= *c;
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

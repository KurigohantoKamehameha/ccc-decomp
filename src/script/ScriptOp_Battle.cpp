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
#include "game/force_inline.h"
#include "game/game_camera.h"
#include "game/at3_globals.h"
#include "game/sound.h"

#define F(k) (((float *)script->pc)[k])

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void FreezeTime(Script *script, int *&frames, Battle *battle)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &frames);
    if (*frames > 0) {
        battle->freezeFrames = *frames;
        battle->timeFlags |= 1;
    }
}

FORCE_INLINE void StartCameraShot(Script *script, int *&shot)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &shot);
    if (*shot >= 0) {
        GameCamera_SetMode((GameCamera *)g_Camera, CAMERA_MODE_SHOT, 0);
        GameCamera_StartShot((GameCamera *)g_Camera, *shot);
    }
}

FORCE_INLINE void ShowUnits(Script *script, Battle *battle, unsigned char *shown)
{
    int *pc = script->pc;
    for (int i = 0; i < 4; i++) {
        pc++;
        shown[i] = *pc != 0;
    }
    Battle_ShowUnits(battle, shown);
    script->pc += 5;
}

inline BattleUnit *UnitAt(Battle *battle, int i)
{
    if (i < 0 || i > 3)
        return 0;
    BattleUnit **units = ((BattleUnit **)battle->units);
    units += i;
    return *units;
}

FORCE_INLINE void StartUnitAction(Script *script, Battle *battle)
{
    int index = script->pc[1];
    int action = script->pc[2];
    BattleUnit *unit = UnitAt(battle, index);
    if (unit)
        BattleUnit_StartAction(unit, action);
    script->pc += 3;
}

FORCE_INLINE void SetFieldModelFlags(Script *script, int *&model, int *&flags)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &model, &flags);
    FieldMap *map = (FieldMap *)BattleEffect_GetField(BattleEffect_GetFieldSlot());
    if (map)
        map->models[*model].flags = *flags;
}

FORCE_INLINE void AddFieldModelFlags(Script *script, int *&model, int *&flags)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &model, &flags);
    FieldMap *map = (FieldMap *)BattleEffect_GetField(BattleEffect_GetFieldSlot());
    if (map)
        map->models[*model].flags |= *flags;
}

int *ScriptOp_Battle(Script *script)
{
    int *a;
    int *b;
    unsigned char shown[4];
    Battle *battle = Battle_Get();
    if (!battle)
        return script->pc;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        SetResult(script, Battle_Load((BattleView *)battle));
        script->pc += 1;
        break;
    case 1:
        SetResult(script, Battle_BeginVsPhase(battle));
        script->pc += 1;
        break;
    case 3:
        SetResult(script, Battle_UpdateCmdInput(battle));
        script->pc += 1;
        break;
    case 4:
        SetResult(script, Battle_UpdateAction(battle));
        script->pc += 1;
        break;
    case 5:
        SetResult(script, Battle_UpdateDownPhase(battle));
        script->pc += 1;
        break;
    case 6:
        SetResult(script, Battle_BeginPhase7(battle));
        script->pc += 1;
        break;
    case 7:
        SetResult(script, Battle_UpdateResultPhase(battle));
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
        SetResult(script, Battle_BeginPhase2(battle, (unsigned char)(*a != 0)));
        break;
    case 16:
        SetResult(script, Battle_BeginPhase3(battle));
        script->pc += 1;
        break;
    case 17:
        SetResult(script, 1);
        script->pc += 1;
        break;
    case 18:
        SetResult(script, 1);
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
        SetResult(script, Battle_SetReturnSpeed(battle));
        script->pc += 1;
        break;
    case 25:
        SetResult(script, Battle_UpdateReturn(battle));
        script->pc += 1;
        break;
    case 26:
        SetResult(script, Battle_IsMainPair(battle));
        script->pc += 1;
        break;
    case 27:
        SetResult(script, Battle_HasDeadUnit(battle));
        script->pc += 1;
        break;
    case 28:
        Battle_TickEffects(battle);
        script->pc += 1;
        break;
    case 29:
        if (!Battle_ShowTickResults(battle))
            return 0;
        script->pc += 1;
        break;
    case 30:
        BattleHud_RequestVs(battle->hud);
        script->pc += 1;
        break;
    case 31:
        if (!BattleHud_LoadVs(battle->hud))
            return 0;
        script->pc += 1;
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleHud_PlayVs(battle->hud, *a);
        break;
    case 33:
        if (!BattleHud_IsVsDone(battle->hud))
            return 0;
        script->pc += 1;
        break;
    case 34:
        BattleHud_ReleaseVs(battle->hud);
        script->pc += 1;
        break;
    case 35: {
        int channel = CHANNEL_VOICE;
        if (Sound_GetAt3State(channel) == AT3_STARTED)
            return 0;
        script->pc += 1;
        break;
    }
    case 36:
        if (Sound_GetAt3State(CHANNEL_VOICE))
            return 0;
        script->pc += 1;
        break;
    case 37:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Battle_PlayVoice(battle, *a, *b);
        break;
    case 38:
        if (Battle_IsVoicePlaying(battle))
            return 0;
        script->pc += 1;
        break;
    case 39:
        SetResult(script, Battle_IsPlayerHouguDone(battle));
        script->pc += 1;
        break;
    case 40:
        SetResult(script, Battle_PlayerCanUseHougu(battle));
        script->pc += 1;
        break;
    case 41:
        Battle_StartPlayerHougu((signed char *)battle);
        script->pc += 1;
        break;
    case 42:
        SetResult(script, 0);
        script->pc += 1;
        break;
    case 43:
        script->pc += 1;
        break;
    case 44:
        SetResult(script, 0);
        script->pc += 1;
        break;
    case 45: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int turn = battle->turn;
        script->res2 = (*a == turn) ? (script->res = 1) : (script->res = 0);
        break;
    }
    case 46:
        script->pc += 1;
        break;
    case 47:
        SetResult(script, Battle_IsKind27LastTurn(battle));
        script->pc += 1;
        break;
    case 48:
        Battle_StartFoeHougu(battle);
        script->pc += 1;
        break;
    case 49:
        SetResult(script, Battle_UpdateFoeAction(battle));
        script->pc += 1;
        break;
    case 50:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Battle_PlayStartVoice(battle, *a);
        break;
    case 51:
        if (Battle_IsStartVoicePlaying(battle))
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
        FreezeTime(script, a, battle);
        break;
    case 92:
        StartCameraShot(script, a);
        break;
    case 100:
        // The last operand is a whole number, unlike the two before it.
        Battle_SetCameraPoint(battle, script->pc[1], script->pc[2], F(3), F(4), (float)script->pc[5]);
        script->pc += 6;
        break;
    case 101:
        Battle_SetCameraAngles(battle, F(1), F(2), F(3), F(4));
        script->pc += 5;
        break;
    case 102:
        Battle_PlaceCamera(battle);
        script->pc += 1;
        break;
    case 103:
        Battle_SetCameraPoint(battle, script->pc[1], script->pc[2], F(3), F(4), (float)script->pc[5]);
        script->pc += 6;
        break;
    case 104:
        Battle_SetCameraAngles(battle, F(1), F(2), F(3), F(4));
        script->pc += 5;
        break;
    case 105:
        Battle_PlaceNextCamera(battle);
        script->pc += 1;
        break;
    case 106:
        ShowUnits(script, battle, shown);
        break;
    case 112:
        StartUnitAction(script, battle);
        break;
    case 113:
        if (!ScreenBreak_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 114:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 115:
        SetResult(script, Battle_IsAutoBattle());
        script->pc += 1;
        break;
    case 116:
        script->res2 = (script->pc[1] == battle->vsType) ? (script->res = 1) : (script->res = 0);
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
        SetFieldModelFlags(script, a, b);
        break;
    case 151:
        AddFieldModelFlags(script, a, b);
        break;
    case 152:
        break;
    case 153:
        break;
    case 154:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleField_ShowShape(*a, (unsigned int)script->pc, *b != 0);
        SkipString(script);
        break;
    case 155:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        HouguField_ShowShape(*a, (unsigned int)script->pc, *b != 0);
        SkipString(script);
        break;
    }
    return script->pc;
}

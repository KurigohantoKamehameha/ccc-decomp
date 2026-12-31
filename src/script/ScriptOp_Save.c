#include "game/game_camera.h"
#include "game/actor_funcs.h"
#include "game/camera_globals.h"
#include "game/checkpoint_funcs.h"
#include "game/day_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/game_funcs.h"
#include "game/game_state_funcs.h"
#include "game/if_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_task.h"
#include "game/script_task_funcs.h"
#include "game/var_funcs.h"
#include "game/force_inline.h"
#include "game/field_obj.h"

int Day_RequestReload(int value);

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void EndEvent(Script *script)
{
    unsigned int flags = g_GameState.flags;
    if (!(flags & (GAME_AREA_CHANGE | GAME_TITLE)) && (flags & 0x100)) {
        if (flags & GAME_DUNGEON)
            ActorMgr_DisableLookAt(1);
        Event_SetActive(0);
        g_Camera->smoothFrame = 30;
        g_Camera->flags |= CAMERA_RESTART_SMOOTH_YAW;
        IfModel_ReleaseAllPacks();
    }
    script->pc += 1;
}

FORCE_INLINE void StartField(Script *script)
{
    char path[32];
    ScriptTask *task;
    ScriptTask *newTask;
    GameState *gameState;
    gameState = 0;
    task = 0;
    newTask = (ScriptTask *)Mem_New(sizeof(ScriptTask));
    gameState = &g_GameState;
    if (newTask) {
        ScriptTask_Init(newTask);
        task = newTask;
    }
    gameState->flags &= GAME_RESUME_POSITION;
    sprintf(path, "field_new/main/0000.dat");
    SetResult(script, ScriptTask_LoadFile(task, path));
    script->pc += 1;
}

FORCE_INLINE void MakePartner(Script *script)
{
    Actor_MakePartner((const char *)(script->pc + 1));
    int *pc = script->pc;
    int size = strlen((const char *)(pc + 1)) + 1;
    script->pc = AFTER_STRING(pc, size, 1);
}

FORCE_INLINE void SetVarIfFlag(Script *script)
{
    int flag = script->pc[1];
    int var = script->pc[2];
    int value = script->pc[3];
    if (Flag_Get(flag)) {
        Var_Set(var, value);
        SetResult(script, 1);
    } else {
        SetResult(script, 0);
    }
    script->pc += 4;
}

FORCE_INLINE void SetVarUnlessFlag(Script *script)
{
    int flag = script->pc[1];
    int var = script->pc[2];
    int value = script->pc[3];
    if (!Flag_Get(flag)) {
        Var_Set(var, value);
        SetResult(script, 1);
    } else {
        SetResult(script, 0);
    }
    script->pc += 4;
}

FORCE_INLINE void TestVarInside(Script *script)
{
    int var = script->pc[1];
    int high = script->pc[3];
    int low = script->pc[2];
    int value = Var_Get(var);
    script->res2 = (value > low && value < high) ? (script->res = 1) : (script->res = 0);
    script->pc += 4;
}

FORCE_INLINE void TestVarWithin(Script *script)
{
    int var = script->pc[1];
    int high = script->pc[3];
    int low = script->pc[2];
    int value = Var_Get(var);
    script->res2 = (value >= low && value <= high) ? (script->res = 1) : (script->res = 0);
    script->pc += 4;
}

FORCE_INLINE void TestVarFrom(Script *script)
{
    int var = script->pc[1];
    int high = script->pc[3];
    int low = script->pc[2];
    int value = Var_Get(var);
    script->res2 = (value >= low && value < high) ? (script->res = 1) : (script->res = 0);
    script->pc += 4;
}

FORCE_INLINE void TestVarUpTo(Script *script)
{
    int var = script->pc[1];
    int high = script->pc[3];
    int low = script->pc[2];
    int value = Var_Get(var);
    script->res2 = (value > low && value <= high) ? (script->res = 1) : (script->res = 0);
    script->pc += 4;
}

int *ScriptOp_Save(Script *script)
{
    int *a;
#ifdef CCC_PORT
    int none = 0;
    int *b = &none;
#else
    int *b;
#endif
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_SetActive(1);
        FieldObj_DeleteByFlags(FIELD_OBJ_SPAWNED_BY_ACTOR);
        script->pc += 1;
        break;
    case 1:
        EndEvent(script);
#ifdef CCC_PORT
        // Four talks lack the command that stops here, and would play again without their event and hang.
        if (script->pc[-4] == 0x37 && script->base + script->pc[-3] == (char *)script->pc)
            script->pc = 0;
#endif
        break;
    case 2:
        Game_LoadInitData();
        script->pc += 1;
        break;
    case 3:
        Game_ReleaseAll();
        script->pc += 2;
        break;
    case 4:
        StartField(script);
        break;
    case 5:
        SetResult(script, Event_IsActive());
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameState_SetAiValue(*a);
        break;
    case 7:
        SetResult(script, GameState_GetAiValue());
        script->pc += 1;
        break;
    case 8:
        Save_Reset();
        script->pc += 1;
        break;
    case 9:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Save_SetServant(*a);
        break;
    case 10:
        MakePartner(script);
        break;
    case 11:
        script->pc += 1;
        break;
    case 12:
        Checkpoint_CreateForRound();
        script->pc += 1;
        break;
    case 13:
        Save_LoadFromDialog();
        script->pc += 1;
        break;
    case 14:
        Day_Advance();
        script->pc += 1;
        break;
    case 15:
        Day_RequestNext();
        script->pc += 1;
        break;
    case 16:
        Save_SnapshotParams();
        script->pc += 1;
        break;
    case 17:
        ObjFile_ReleaseByFlags(0x100, 0);
        script->pc += 1;
        break;
    case 18:
        Checkpoint_Load();
        script->pc += 1;
        break;
    case 19:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetDoor(*a, *b);
        break;
    case 20:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetDoor(*a));
        break;
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Save_SetResumePoint(*a, -1, -1);
        break;
    case 22:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetSwitch(*a, *b);
        break;
    case 23:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetSwitch(*a));
        break;
    case 25:
        SetResult(script, Save_GetDifficulty());
        script->pc += 1;
        break;
    case 26:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Day_Set(*a);
        break;
    case 27:
        Checkpoint_Store();
        script->pc += 1;
        break;
    case 28:
        Checkpoint_Restore();
        script->pc += 1;
        break;
    case 29:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Day_RequestReload(*a);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetObject(*a, *b);
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetObject(*a));
        break;
    // Cases 32 to 40 that set a flag read only one operand, so *b is not defined in the original.
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv1(*a, *b);
        break;
    case 33:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetShieldLv1(*a));
        break;
    case 34:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv2(*a, *b);
        break;
    case 35:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetShieldLv2(*a));
        break;
    case 36:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv3(*a, *b);
        break;
    case 37:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetShieldLv3(*a));
        break;
    case 38:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetFloorObject(*a, *b);
        break;
    case 39:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetFloorObject(*a));
        break;
    case 40:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetJinakoDoor(*a, *b);
        break;
    case 41:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetJinakoDoor(*a));
        break;
    case 42:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetAreaFloor(*a, *b);
        break;
    case 43:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetAreaFloor(*a));
        break;
    case 44:
        Flag_SetShield(script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 45:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetShield(*a));
        break;
    case 46:
        Flag_SetShieldInArea(script->pc[1], script->pc[2], script->pc[3]);
        script->pc += 4;
        break;
    case 47:
        Flag_SetJinakoDoorInArea(script->pc[1], script->pc[2], script->pc[3]);
        script->pc += 4;
        break;
    case 48:
        Flag_SetFloorObjectInArea(script->pc[1], script->pc[2], script->pc[3]);
        script->pc += 4;
        break;
    case 100:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_Set(*a, *b);
        break;
    case 101:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_Get(*a));
        break;
    case 102:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Var_Set(*a, *b);
        break;
    case 103:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Var_Get(*a));
        break;
    case 104:
        SetResult(script, Day_GetNumberInRound(-1));
        script->pc += 1;
        break;
    case 105:
        SetResult(script, Day_GetIndexInRound(-1));
        script->pc += 1;
        break;
    case 106:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetRareTreasure(*a));
        break;
    case 107:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        SetResult(script, Flag_GetTreasure(*a));
        break;
    case 108:
        SetVarIfFlag(script);
        break;
    case 109:
        SetVarUnlessFlag(script);
        break;
    case 120:
        SetResult(script, 0);
        script->pc += 1;
        break;
    case 121:
        SetResult(script, 0);
        script->pc += 1;
        break;
    case 122:
        TestVarInside(script);
        break;
    case 123:
        TestVarWithin(script);
        break;
    case 124:
        TestVarFrom(script);
        break;
    case 125:
        TestVarUpTo(script);
        break;
    }
    return script->pc;
}

#include "game/game_camera.h"
#include "game/checkpoint_funcs.h"
#include "game/day_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_funcs.h"
#include "game/game_state_funcs.h"
#include "game/if_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/save_funcs.h"
#include "game/script.h"
#include "game/script_task.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/script_task_funcs.h"
#include "game/var_funcs.h"
typedef struct GameCamera GameCamera;

GameCamera *g_Camera;
char D_08A1DDA8[1];
int func_08806800();

int *ScriptOp_Save(Script *script)
{
    int *a;
    int *b;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_SetActive(1);
        FieldObj_DeleteByFlags(0x20000000);
        script->pc += 1;
        break;
    case 1: {
        unsigned int flags = g_GameState.flags;
        if (!(flags & 0x40200) && (flags & 0x100)) {
            if (flags & 0x40)
                ActorMgr_DisableLookAt(1);
            Event_SetActive(0);
            g_Camera->smoothFrame = 0x1E;
            g_Camera->flags |= 0x40;
            IfModel_ReleaseAllPacks();
        }
    }
        script->pc += 1;
        break;
    case 2:
        Game_LoadInitData();
        script->pc += 1;
        break;
    case 3:
        Game_ReleaseAll();
        script->pc += 2;
        break;
    case 4: {
        char buf[32];
        ScriptTask *task;
        ScriptTask *newTask;
        GameState *gameState;
        gameState = 0;
        task = 0;
        newTask = (ScriptTask *)Mem_New(0x140);
        gameState = &g_GameState;
        if (newTask) {
            ScriptTask_Init(newTask);
            task = newTask;
        }
        gameState->flags &= 0x800;
        sprintf(buf, D_08A1DDA8);
        result = ScriptTask_LoadFile(task, buf);
        script->res = result;
        script->res2 = result;
    }
        script->pc += 1;
        break;
    case 5:
        result = Event_IsActive();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameState_SetAiValue((*a));
        break;
    case 7:
        result = GameState_GetAiValue();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 8:
        Save_Reset();
        script->pc += 1;
        break;
    case 9:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Save_SetServant((*a));
        break;
    case 10:
        Actor_MakePartner(script->pc + 1);
        {
            int len;
            int *pc = script->pc;
            len = strlen((const char *)(pc + 1)) + 1;
            script->pc = (int *)((char *)pc + ((((len + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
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
        Flag_SetDoor((*a), (*b));
        break;
    case 20:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetDoor((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Save_SetResumePoint((*a), -1, -1);
        break;
    case 22:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetSwitch((*a), (*b));
        break;
    case 23:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetSwitch((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 25:
        result = Save_GetDifficulty();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 26:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Day_Set((*a));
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
        func_08806800(*a);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetObject((*a), (*b));
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetObject((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv1((*a), (*b));
        break;
    case 33:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetShieldLv1((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 34:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv2((*a), (*b));
        break;
    case 35:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetShieldLv2((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 36:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv3((*a), (*b));
        break;
    case 37:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetShieldLv3((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 38:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetFloorObject((*a), (*b));
        break;
    case 39:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetFloorObject((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 40:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetJinakoDoor((*a), (*b));
        break;
    case 41:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetJinakoDoor((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 42:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetAreaFloor((*a), (*b));
        break;
    case 43:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetAreaFloor((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 44:
        Flag_SetShield(script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 45:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetShield((*a));
        script->res = result;
        script->res2 = result;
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
        Flag_Set((*a), (*b));
        break;
    case 101:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_Get((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 102:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Var_Set((*a), (*b));
        break;
    case 103:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Var_Get((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 104:
        result = Day_GetNumberInRound(-1);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 105:
        result = Day_GetIndexInRound(-1);
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 106:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetRareTreasure((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 107:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Flag_GetTreasure((*a));
        script->res = result;
        script->res2 = result;
        break;
    case 108: {
        int arg = script->pc[1];
        int x = script->pc[2];
        int y = script->pc[3];
        if (Flag_Get(arg)) {
            Var_Set(x, y);
            script->res = 1;
            script->res2 = 1;
        } else {
            script->res = 0;
            script->res2 = 0;
        }
    }
        script->pc += 4;
        break;
    case 109: {
        int arg = script->pc[1];
        int x = script->pc[2];
        int y = script->pc[3];
        if (!Flag_Get(arg)) {
            Var_Set(x, y);
            script->res = 1;
            script->res2 = 1;
        } else {
            script->res = 0;
            script->res2 = 0;
        }
    }
        script->pc += 4;
        break;
    case 120:
        script->res = 0;
        script->res2 = 0;
        script->pc += 1;
        break;
    case 121:
        script->res = 0;
        script->res2 = 0;
        script->pc += 1;
        break;
    case 122: {
        int arg = script->pc[1];
        int hi = script->pc[3];
        int lo = script->pc[2];
        int v = Var_Get(arg);
        script->res2 = (v > lo && v < hi) ? (script->res = 1) : (script->res = 0);
    }
        script->pc += 4;
        break;
    case 123: {
        int arg = script->pc[1];
        int hi = script->pc[3];
        int lo = script->pc[2];
        int v = Var_Get(arg);
        script->res2 = (v >= lo && v <= hi) ? (script->res = 1) : (script->res = 0);
    }
        script->pc += 4;
        break;
    case 124: {
        int arg = script->pc[1];
        int hi = script->pc[3];
        int lo = script->pc[2];
        int v = Var_Get(arg);
        script->res2 = (v >= lo && v < hi) ? (script->res = 1) : (script->res = 0);
    }
        script->pc += 4;
        break;
    case 125: {
        int arg = script->pc[1];
        int hi = script->pc[3];
        int lo = script->pc[2];
        int v = Var_Get(arg);
        script->res2 = (v > lo && v <= hi) ? (script->res = 1) : (script->res = 0);
    }
        script->pc += 4;
        break;
    }
    return script->pc;
}

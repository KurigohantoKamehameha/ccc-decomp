#include "game/game_camera.h"
#include "game/checkpoint_funcs.h"
#include "game/day_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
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
int Flag_Get();
int Flag_Set();
int Flag_SetFloorObject();
int Flag_SetObject();
int Flag_GetRareTreasure();
int Flag_GetTreasure();
int Flag_SetDoor();
int Flag_GetDoor();
int Flag_GetObject();
int Flag_SetShieldLv1();
int Flag_GetShieldLv1();
int Flag_SetShieldLv2();
int Flag_GetShieldLv2();
int Flag_SetShieldLv3();
int Flag_GetShieldLv3();
int Flag_SetFloorObjectInArea();
int Flag_GetFloorObject();
int Flag_SetJinakoDoor();
int Flag_SetJinakoDoorInArea();
int Flag_GetJinakoDoor();
int Flag_SetAreaFloor();
int Flag_GetAreaFloor();
int Flag_SetShield();
int Flag_GetShield();
int Flag_SetShieldInArea();
int Flag_SetSwitch();
int Flag_GetSwitch();
int func_08806800();

int *ScriptOp_Save(Script *script)
{
    int *a;
    int *b;
    int r;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_SetActive(1);
        FieldObj_DeleteByFlags(0x20000000);
        script->pc += 1;
        break;
    case 1: {
        unsigned int f = g_GameState.flags;
        if (!(f & 0x40200) && (f & 0x100)) {
            if (f & 0x40)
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
        ScriptTask *t;
        ScriptTask *m;
        GameState *gs;
        gs = 0;
        t = 0;
        m = (ScriptTask *)Mem_New(0x140);
        gs = &g_GameState;
        if (m) {
            ScriptTask_Init(m);
            t = m;
        }
        gs->flags &= 0x800;
        sprintf(buf, D_08A1DDA8);
        r = ScriptTask_LoadFile(t, buf);
        script->res = r;
        script->res2 = r;
    }
        script->pc += 1;
        break;
    case 5:
        r = Event_IsActive();
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameState_SetAiValue((*a));
        break;
    case 7:
        r = GameState_GetAiValue();
        script->res = r;
        script->res2 = r;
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
            int n;
            int *pc = script->pc;
            n = strlen((const char *)(pc + 1)) + 1;
            script->pc = (int *)((char *)pc + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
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
        Flag_SetDoor(*a, *b);
        break;
    case 20:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetDoor(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Save_SetResumePoint((*a), -1, -1);
        break;
    case 22:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetSwitch(*a, *b);
        break;
    case 23:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetSwitch(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 25:
        r = Save_GetDifficulty();
        script->res = r;
        script->res2 = r;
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
        Flag_SetObject(*a, *b);
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetObject(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv1(*a, *b);
        break;
    case 33:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetShieldLv1(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 34:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv2(*a, *b);
        break;
    case 35:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetShieldLv2(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 36:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetShieldLv3(*a, *b);
        break;
    case 37:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetShieldLv3(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 38:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetFloorObject(*a, *b);
        break;
    case 39:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetFloorObject(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 40:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Flag_SetJinakoDoor(*a, *b);
        break;
    case 41:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetJinakoDoor(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 42:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Flag_SetAreaFloor(*a, *b);
        break;
    case 43:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetAreaFloor(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 44:
        Flag_SetShield(script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 45:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetShield(*a);
        script->res = r;
        script->res2 = r;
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
        r = Flag_Get(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 102:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Var_Set((*a), (*b));
        break;
    case 103:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Var_Get((*a));
        script->res = r;
        script->res2 = r;
        break;
    case 104:
        r = Day_GetNumberInRound(-1);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 105:
        r = Day_GetIndexInRound(-1);
        script->res = r;
        script->res2 = r;
        script->pc += 1;
        break;
    case 106:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetRareTreasure(*a);
        script->res = r;
        script->res2 = r;
        break;
    case 107:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = Flag_GetTreasure(*a);
        script->res = r;
        script->res2 = r;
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

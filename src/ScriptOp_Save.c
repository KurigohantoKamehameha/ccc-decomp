#include "game/game_camera.h"
#include "game/script.h"
#include "game/script_task.h"
void ScriptTask_Init(ScriptTask *t);
typedef struct GameState GameState;
struct GameState { int pauseMode; unsigned int flags; };
typedef struct GameCamera GameCamera;

GameState g_GameState;
GameCamera *g_Camera;
char D_08A1DDA8[1];
void *Mem_New(int);
unsigned int strlen(const char *);
int sprintf(char *, const char *, ...);
int ScriptTask_LoadFile(ScriptTask *, char *);
int Flag_Get();
int Flag_Set();
int Flag_SetFloorObject();
int Flag_SetObject();
int Game_LoadInitData();
int Var_Get();
int Var_Set();
int Event_SetActive();
int Event_IsActive();
int Day_GetIndexInRound();
int Day_GetNumberInRound();
int GameState_SetAiValue();
int GameState_GetAiValue();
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
int Save_SetServant();
int Actor_MakePartner();
int Day_Advance();
int Day_Set();
int func_08806800();
int Day_RequestNext();
int Save_SnapshotParams();
int Game_ReleaseAll();
int Save_Reset();
int Save_GetDifficulty();
int Save_LoadFromDialog();
int Checkpoint_Load();
int Checkpoint_Store();
int Checkpoint_Restore();
int Checkpoint_CreateForRound();
int Save_SetResumePoint();
int ActorMgr_DisableLookAt();
int IfModel_ReleaseAllPacks();
int FieldObj_DeleteByFlags();
int ObjFile_ReleaseByFlags();
int *ScriptOp_Save(Script *s)
{
    int *a;
    int *b;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_SetActive(1);
        FieldObj_DeleteByFlags(0x20000000);
        s->pc += 1;
        break;
    case 1:
        {
            unsigned int f = g_GameState.flags;
            if (!(f & 0x40200) && (f & 0x100)) {
                if (f & 0x40) ActorMgr_DisableLookAt(1);
                Event_SetActive(0);
                g_Camera->smoothFrame = 0x1E;
                g_Camera->flags |= 0x40;
                IfModel_ReleaseAllPacks();
            }
        }
        s->pc += 1;
        break;
    case 2:
        Game_LoadInitData();
        s->pc += 1;
        break;
    case 3:
        Game_ReleaseAll();
        s->pc += 2;
        break;
    case 4:
        {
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
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 5:
        r = Event_IsActive();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        GameState_SetAiValue(*a);
        break;
    case 7:
        r = GameState_GetAiValue();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 8:
        Save_Reset();
        s->pc += 1;
        break;
    case 9:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Save_SetServant(*a);
        break;
    case 10:
        Actor_MakePartner(s->pc + 1);
        {
            int n;
            int *pc = s->pc;
            n = strlen((const char *)(pc + 1)) + 1;
            s->pc = (int *)((char *)pc + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 11:
        s->pc += 1;
        break;
    case 12:
        Checkpoint_CreateForRound();
        s->pc += 1;
        break;
    case 13:
        Save_LoadFromDialog();
        s->pc += 1;
        break;
    case 14:
        Day_Advance();
        s->pc += 1;
        break;
    case 15:
        Day_RequestNext();
        s->pc += 1;
        break;
    case 16:
        Save_SnapshotParams();
        s->pc += 1;
        break;
    case 17:
        ObjFile_ReleaseByFlags(0x100, 0);
        s->pc += 1;
        break;
    case 18:
        Checkpoint_Load();
        s->pc += 1;
        break;
    case 19:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_SetDoor(*a, *b);
        break;
    case 20:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetDoor(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Save_SetResumePoint(*a, -1, -1);
        break;
    case 22:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_SetSwitch(*a, *b);
        break;
    case 23:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetSwitch(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 25:
        r = Save_GetDifficulty();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 26:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Day_Set(*a);
        break;
    case 27:
        Checkpoint_Store();
        s->pc += 1;
        break;
    case 28:
        Checkpoint_Restore();
        s->pc += 1;
        break;
    case 29:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08806800(*a);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_SetObject(*a, *b);
        break;
    case 31:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetObject(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 32:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetShieldLv1(*a, *b);
        break;
    case 33:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetShieldLv1(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 34:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetShieldLv2(*a, *b);
        break;
    case 35:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetShieldLv2(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 36:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetShieldLv3(*a, *b);
        break;
    case 37:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetShieldLv3(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 38:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetFloorObject(*a, *b);
        break;
    case 39:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetFloorObject(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 40:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetJinakoDoor(*a, *b);
        break;
    case 41:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetJinakoDoor(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 42:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_SetAreaFloor(*a, *b);
        break;
    case 43:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetAreaFloor(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 44:
        Flag_SetShield(s->pc[1], s->pc[2]);
        s->pc += 3;
        break;
    case 45:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetShield(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 46:
        Flag_SetShieldInArea(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 47:
        Flag_SetJinakoDoorInArea(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 48:
        Flag_SetFloorObjectInArea(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 100:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_Set(*a, *b);
        break;
    case 101:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_Get(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 102:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Var_Set(*a, *b);
        break;
    case 103:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Var_Get(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 104:
        r = Day_GetNumberInRound(-1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 105:
        r = Day_GetIndexInRound(-1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 106:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetRareTreasure(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 107:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_GetTreasure(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 108:
        {
            int arg = s->pc[1];
            int x = s->pc[2];
            int y = s->pc[3];
            if (Flag_Get(arg)) {
                Var_Set(x, y);
                s->res = 1;
                s->res2 = 1;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 4;
        break;
    case 109:
        {
            int arg = s->pc[1];
            int x = s->pc[2];
            int y = s->pc[3];
            if (!Flag_Get(arg)) {
                Var_Set(x, y);
                s->res = 1;
                s->res2 = 1;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 4;
        break;
    case 120:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 121:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 122:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v > lo && v < hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 123:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v >= lo && v <= hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 124:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v >= lo && v < hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 125:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v > lo && v <= hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    }
    return s->pc;
}

#include "game/script.h"
#include "game/save.h"

typedef struct Row {
    char p0[0x1C];
    char *text;
    char tail[480 - 0x20];
} Row;

int Advice_IsDone();
int Advice_Open();
int Backlog_Clear();
int Bpt_IsDone();
int Choice_ClearBg();
int Choice_Commit();
int Choice_IsDone();
int Choice_Prepare();
int DayEnd_IsDone();
int DayEnd_Open();
int DayResult_LoadAssets();
int DungeonHud_Close();
int DungeonHud_LoadMinimap();
int DungeonHud_Open();
int GameOver_LoadAssets();
int Hunting_LoadAssets();
int Mission_IsDone();
int Mission_Open();
int NameEntry_IsDone();
int NameEntry_Open();
int Poem_IsDone();
int Poem_Open();
int Progress_IsDone();
int Progress_Open();
int ReizyuLeo_IsDone();
int ReizyuLeo_Open();
int Reizyu_IsDone();
int Reizyu_Open();
int SgDir_IsDone();
int SgDir_Open();
int Sg_IsDone();
int Sg_Open();
int Shop_ReleasePack();
int Shop_RequestPack();
int StaffRoll_IsDone();
int StaffRoll_Open();
int SvtSelect_IsDone();
int SvtSelect_Open();
int Title_LoadAssets();
void CommonUi_ShowNoise(unsigned char a);
int Save_SetObjective();
int GameFlow_StartLoadWait();
int GameUi_SetNamePlateLayer();
int GameUi_SetDialogTextLayer();
int GameUi_SetDialogFrameLayer();
void SaveData_SetNameShift(unsigned char a);
int TitleAdvice_Open();
int TitleAdvice_IsOpen();
void Bpt_Open(char *a, int b);
int Bpt_IsShown();
int DeadEnd_Open();
int DeadEnd_IsDone();
int EventUI_Open();
int EventUI_Close();
int EventUI_IsFinished();
int EventUI_IsReady();
void *EventUI_Get(void);
void EventUI_SetMotion(void *o, int a, unsigned char b);
int EventUI_IsMotionDone();
int GameOver_Unload();
int GameOver_IsDone();
int IfModel_Open();
int IfModel_Close();
int IfModel_IsOpen();
int IfModel_IsLoaded();
int IfModel_IsMotionDone();
int IfModel_RequestPack();
int InfoMatrix_Open();
int InfoMatrix_Get();
int InfoMatrix_GetIconState();
int InfoMatPop_OpenEx();
int InfoMatPop_Open();
int InfoMatPop_IsOpen();
int ModeSelect_Open();
int ModeSelect_IsOpen();
void *SkillIcon_Get(void);
int SkillIcon_ScriptShow();
int SkillIcon_ScriptHide();
int Osioki_Open();
int Osioki_Start();
int Osioki_IsModeDone();
int Osioki_IsReady();
int Osioki_SetMode();
int Osioki_GetChoice();
int Osioki_GetHp();
int Osioki_StartMotion12();
int Osioki_StartMotion14();
int Osioki_IsMotionDone();
int Osioki_Damage();
int Osioki_IsDamageDone();
void Osioki_ShowLayouts(unsigned char a);
int Osioki_EndEffect();
int SaveMenu_Open();
int SaveMenu_IsDone();
int Sg_Start();
int Shop_Open();
int Shop_GetInstance();
int Title_Close();
int Title_IsDone();
int Tutorial_IsOpen();
int Tutorial_IsLoaded();
int Tutorial_Open();
int Tutorial_RequestPack();
int Equip_ClearSlot0();
int Equip_ClearSlot1();
int Equip_GetSlot0();
int Equip_GetSlot1();
int AreaRoute_Open();
int AreaRoute_Exists();
int AreaRoute_IsFinished();
int AreaRoute_Close();
int DungeonMenu_SetArea();
int DungeonHud_Show();
int DungeonHud_Hide();
int DungeonHud_HideMap();
int DungeonHud_ShowMap();
int DungeonHud_ShowStatus();
int DungeonHud_HideStatus();
int DungeonHud_ShowCounters();
int DungeonHud_HideCounters();
void DungeonHud_SetEnemyFlag(int a, unsigned char b);
int DungeonHud_ClearAllMessages();
int DungeonHud_ClearLog();
int DungeonHud_PlayMotion2();
int DungeonHud_PlayMotion3();
int DungeonHud_Enable();
int DungeonHud_Disable();
void DungeonHud_PushLog(int a, char *b, int c, int d, int e);
int AreaTitle_Open();
int AreaTitle_Get();
int HuntingHud_Close();
int HuntingHud_Show();
int HuntingHud_Hide();
int HuntingHud_ClearHidden();
int HuntingHud_SetHidden();
int HuntingGet_Open();
int HuntingGet_IsOpen();
int HuntingGet_IsWaiting();
int HuntingGet_SetFlag2();
int Hunting_RequestPack();
int TriggerGet_Open();
int TriggerGet_IsOpen();
int TriggerUse_Open();
int TriggerUse_IsOpen();
int Minimap_RevealAll();
int Beginning_Open();
int Beginning_IsOpen();
int DayResult_Unload();
int DayResult_Finish();
int DayResult_GetState();
int DungeonSelect_Open();
int DungeonSelect_Get();
void Choice_SetItem(int a, char *b, unsigned char c);
int MyRoom_Open();
int MyRoom_Close();
int MyRoom_IsClosed();
int MyRoom_IsReady();
void *MyRoom_Get(void);
int MyRoom_GetResult();
int MyRoom_IsChanged();
int MyRoom_ClearChanged();
void MyRoom_SetIconVisible(void *o, unsigned char a);
void MyRoom_PlayMotion(void *o, int a, unsigned char b, unsigned char c);
int MyRoom_CheckMotionStop();
int Poem_Start();
int Poem_IsOpen();
void Backlog_SetCurrentBuffer(char *a);
void Backlog_Add(char *a, char *b, unsigned char c);
int Backlog_EndBlock();
int Backlog_ClearCurrent();
int BgField_GetMap();

int *ScriptOp_Game(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int *p = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = p;
        int off = *p;
        Bpt_Open(s->base + off, *a);
        s->pc += 1;
    } break;
    case 1:
        Bpt_IsDone();
        s->pc += 1;
        break;
    case 2:
        Progress_Open(s->pc[1]);
        s->pc += 2;
        break;
    case 3:
        if (!Progress_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 4: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        s->res2 = ((x == 0x35 && y == 10) || (x == 10 && y == 0x35))   ? (s->res = 0)
                  : ((x == 0x36 && y == 11) || (x == 11 && y == 0x36)) ? (s->res = 0)
                  : ((x == 0x37 && y == 12) || (x == 12 && y == 0x37)) ? (s->res = 0)
                  : ((x == 0x38 && y == 41) || (x == 41 && y == 0x38)) ? (s->res = 0)
                  : ((x == 0x39 && y == 0) || (x == 0 && y == 0x39))   ? (s->res = 0)
                  : ((x == 0x3A && y == 1) || (x == 1 && y == 0x3A))   ? (s->res = 0)
                  : ((x == 0x3B && y == 43) || (x == 43 && y == 0x3B)) ? (s->res = 0)
                  : ((x == 0x3C && y == 25) || (x == 25 && y == 0x3C)) ? (s->res = 0)
                  : ((x == 0x3D && y == 2) || (x == 2 && y == 0x3D))   ? (s->res = 0)
                  : ((x == 0x3E && y == 42) || (x == 42 && y == 0x3E)) ? (s->res = 0)
                  : ((x == 0x3F && y == 37) || (x == 37 && y == 0x3F)) ? (s->res = 0)
                  : ((x == 0x40 && y == 33) || (x == 33 && y == 0x40)) ? (s->res = 0)
                  : ((x == 0x41 && y == 36) || (x == 36 && y == 0x41)) ? (s->res = 0)
                                                                       : (s->res = x - y);
    } break;
    case 6:
        Poem_Open();
        s->pc += 1;
        break;
    case 7:
        if (!Poem_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 8:
        Poem_Start(s->pc[1]);
        s->pc += 2;
        break;
    case 9:
        if (Poem_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 10: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int x = *a;
        int off = *s->pc;
        Choice_SetItem(x, s->base + off, *b != 0);
        s->pc += 1;
    } break;
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Choice_Prepare(*a);
        break;
    case 12:
        r = Choice_ClearBg();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Choice_Commit(*a);
        break;
    case 14:
        r = Choice_IsDone();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 15:
        CommonUi_ShowNoise(s->pc[1] != 0);
        s->pc += 2;
        break;
    case 16: {
        int v = s->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetNamePlateLayer(v);
    }
        s->pc += 2;
        break;
    case 17: {
        int v = s->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetDialogTextLayer(v);
    }
        s->pc += 2;
        break;
    case 18: {
        int v = s->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetDialogFrameLayer(v);
    }
        s->pc += 2;
        break;
    case 20: {
        int off = s->pc[1];
        Backlog_SetCurrentBuffer(s->base + off);
    }
        s->pc += 2;
        break;
    case 21: {
        int v = Script_Arg(s, s->pc[3]);
        unsigned char fl = 0;
        int *p;
        if (v == 10)
            fl = 1;
        p = s->pc;
        int off = p[1];
        Backlog_Add(s->base + off, ((Row *)s->owner->tasks)[p[2]].text, fl);
    }
        s->pc += 4;
        break;
    case 22:
        Backlog_Clear();
        s->pc += 1;
        break;
    case 23:
        Backlog_ClearCurrent();
        s->pc += 1;
        break;
    case 24:
        Backlog_EndBlock(0);
        s->pc += 1;
        break;
    case 25:
        Backlog_EndBlock(1);
        s->pc += 1;
        break;
    case 26:
        DeadEnd_Open(s->pc[1], 0);
        s->pc += 2;
        break;
    case 27:
        if (!DeadEnd_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 28:
        DeadEnd_Open(s->pc[1], 1);
        s->pc += 2;
        break;
    case 29:
        DeadEnd_Open(s->pc[1], 2);
        s->pc += 2;
        break;
    case 30:
        DayResult_LoadAssets();
        DayResult_Finish();
        s->pc += 1;
        break;
    case 31:
        if (!DayResult_GetState())
            return 0;
        s->pc += 1;
        break;
    case 32:
        DayResult_Unload();
        s->pc += 1;
        break;
    case 33:
        DayEnd_Open();
        s->pc += 1;
        break;
    case 34:
        if (!DayEnd_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 35: {
        int v = s->pc[1];
        if (v >= 0 && v < 9) {
            Sg_Open(1, v);
            Sg_Start();
        }
    }
        s->pc += 2;
        break;
    case 36:
        if (!Sg_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 37:
        SgDir_Open(s->pc[1]);
        s->pc += 2;
        break;
    case 38:
        if (!SgDir_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 40:
        MyRoom_Open();
        s->pc += 1;
        break;
    case 41:
        r = MyRoom_IsClosed() != 0;
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 42: {
        void *o;
        r = 0;
        o = MyRoom_Get();
        if (o)
            r = MyRoom_GetResult(o);
        s->res = r;
        s->res2 = r;
    }
        s->pc += 1;
        break;
    case 43: {
        void *o;
        r = 0;
        o = MyRoom_Get();
        if (o)
            r = MyRoom_IsChanged(o) != 0;
        s->res = r;
        s->res2 = r;
    }
        s->pc += 1;
        break;
    case 44: {
        void *o = MyRoom_Get();
        if (o)
            MyRoom_ClearChanged(o);
    }
        s->pc += 1;
        break;
    case 45: {
        int v = s->pc[1];
        void *o = MyRoom_Get();
        if (o)
            MyRoom_SetIconVisible(o, v != 0);
    }
        s->pc += 2;
        break;
    case 46: {
        int x = s->pc[1];
        int y = s->pc[2];
        int z = s->pc[3];
        void *o = MyRoom_Get();
        if (o)
            MyRoom_PlayMotion(o, x, y != 0, z != 0);
    }
        s->pc += 4;
        break;
    case 47: {
        void *o = MyRoom_Get();
        if (o) {
            if (!MyRoom_CheckMotionStop(o))
                return 0;
            s->pc += 1;
        } else {
            s->pc += 1;
        }
    } break;
    case 48:
        MyRoom_Close();
        s->pc += 1;
        break;
    case 49:
        if (!MyRoom_IsReady())
            return 0;
        s->pc += 1;
        break;
    case 50: {
        void *o = SkillIcon_Get();
        if (o)
            SkillIcon_ScriptShow(o);
    }
        s->pc += 1;
        break;
    case 51: {
        void *o = SkillIcon_Get();
        if (o)
            SkillIcon_ScriptHide(o);
    }
        s->pc += 1;
        break;
    case 52:
        DeadEnd_Open(s->pc[1], 3);
        s->pc += 2;
        break;
    case 53:
        DeadEnd_Open(s->pc[1], 4);
        s->pc += 2;
        break;
    case 54:
        Mission_Open(0);
        s->pc += 1;
        break;
    case 55:
        if (!Mission_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 56:
        Mission_Open(1);
        s->pc += 1;
        break;
    case 60:
        s->pc += 1;
        NameEntry_Open();
    case 61:
        if (NameEntry_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 62:
        Reizyu_Open(s->pc[1]);
        s->pc += 2;
    case 63:
        if (!Reizyu_IsDone()) {
            s->pc += 1;
            break;
        }
        return 0;
    case 64:
        Save_SetObjective(s->pc[1]);
        s->pc += 2;
        break;
    case 65:
        Advice_Open();
        s->pc += 1;
        break;
    case 66:
        if (!Advice_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 67:
        StaffRoll_Open();
        s->pc += 1;
        break;
    case 68:
        if (!StaffRoll_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 70:
        DungeonHud_Open();
        s->pc += 1;
        break;
    case 71:
        DungeonHud_Close();
        s->pc += 1;
        break;
    case 72:
        DungeonHud_PlayMotion2();
        s->pc += 1;
        break;
    case 73:
        DungeonHud_PlayMotion3();
        s->pc += 1;
        break;
    case 74:
        DungeonHud_Enable();
        s->pc += 1;
        break;
    case 75:
        DungeonHud_Disable();
        s->pc += 1;
        break;
    case 76:
        DungeonHud_Show();
        s->pc += 1;
        break;
    case 77:
        DungeonHud_Hide();
        s->pc += 1;
        break;
    case 78:
        DungeonHud_LoadMinimap();
        s->pc += 1;
        break;
    case 79:
        DungeonHud_ClearAllMessages();
        s->pc += 1;
        break;
    case 80: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        s->pc = Script_ReadOperand(s, s->pc, &f);
        int ol21856 = *b;
        char *n = s->base + ol21856;
        int *q = (int *)(s->base + *d);
        DungeonHud_PushLog(*a, n, *q, *e, *f);
    } break;
    case 81:
        DungeonHud_HideStatus();
        s->pc += 1;
        break;
    case 82:
        DungeonHud_ClearLog();
        s->pc += 1;
        break;
    case 83:
        DungeonHud_SetEnemyFlag(s->pc[1], s->pc[2] != 0);
        s->pc += 3;
        break;
    case 84:
        ReizyuLeo_Open();
        s->pc += 1;
        break;
    case 85:
        if (ReizyuLeo_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 86:
        DungeonHud_ShowStatus();
        s->pc += 1;
        break;
    case 87:
        DungeonHud_ShowMap();
        s->pc += 1;
        break;
    case 88:
        DungeonHud_HideMap();
        s->pc += 1;
        break;
    case 92:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        DungeonMenu_SetArea(*a, *b);
        break;
    case 100:
        Hunting_LoadAssets();
        s->pc += 1;
        break;
    case 101:
        HuntingHud_Close();
        s->pc += 1;
        break;
    case 103:
        HuntingHud_ClearHidden();
        s->pc += 1;
        break;
    case 104:
        HuntingHud_SetHidden();
        s->pc += 1;
        break;
    case 105:
        AreaTitle_Open(s->pc[1]);
        s->pc += 2;
        break;
    case 106:
        if (AreaTitle_Get())
            return 0;
        s->pc += 1;
        break;
    case 107:
        HuntingHud_Show();
        s->pc += 1;
        break;
    case 108:
        HuntingHud_Hide();
        s->pc += 1;
        break;
    case 110:
        s->pc += 1;
        Shop_Open();
        return 0;
    case 111:
        if (Shop_GetInstance())
            return 0;
        s->pc += 1;
        break;
    case 112:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Shop_RequestPack();
        break;
    case 113:
        Shop_ReleasePack();
        s->pc += 1;
        break;
    case 114:
        DungeonHud_ShowCounters();
        s->pc += 1;
        break;
    case 115:
        DungeonHud_HideCounters();
        s->pc += 1;
        break;
    case 120:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        InfoMatPop_OpenEx(*a, *b);
        s->pc += 1;
        break;
    case 121:
        if (InfoMatPop_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 122: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = InfoMatrix_GetIconState(*a);
        s->res = 0;
        s->res2 = 0;
        switch (v) {
        case 0:
            s->res = 0;
            s->res2 = 0;
            break;
        case 1:
            s->res = 1;
            s->res2 = 1;
            break;
        case 2:
            s->res = 2;
            s->res2 = 2;
            break;
        }
    } break;
    case 123:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        InfoMatPop_Open(*a, *b);
        break;
    case 124:
        InfoMatrix_Open(0, s->pc[1]);
        s->pc += 2;
        break;
    case 125:
        if (InfoMatrix_Get())
            return 0;
        s->pc += 1;
        break;
    case 130:
        GameOver_LoadAssets();
        s->pc += 1;
        break;
    case 131:
        GameOver_Unload();
        s->pc += 1;
        break;
    case 132:
        r = GameOver_IsDone();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 140:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Tutorial_Open(*a);
        break;
    case 141:
        if (Tutorial_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 142:
        if (!Tutorial_IsLoaded())
            return 0;
        s->pc += 1;
        break;
    case 143:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Tutorial_RequestPack(*a);
        break;
    case 150:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        GameFlow_StartLoadWait();
        break;
    case 160:
        Title_LoadAssets();
        s->pc += 1;
        break;
    case 161:
        Title_Close();
        s->pc += 1;
        break;
    case 162:
        r = Title_IsDone();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 169:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        SaveMenu_Open(2, *a, *b);
        break;
    case 170:
        SaveMenu_Open(1, -1, -1);
        s->pc += 1;
        break;
    case 171:
        if (!SaveMenu_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 172:
        SaveMenu_Open(2, -1, -1);
        s->pc += 1;
        break;
    case 173:
        SaveMenu_Open(3, -1, -1);
        s->pc += 1;
        break;
    case 174:
        SaveMenu_Open(2, s->pc[1], s->pc[2]);
        s->pc += 3;
        break;
    case 175:
        SaveMenu_Open(5, -1, -1);
        s->pc += 1;
        break;
    case 176: {
        int v;
        int x = 0;
        if (s->pc[1] == 0)
            x = Equip_GetSlot0();
        else if (s->pc[1] == 1)
            x = Equip_GetSlot1();
        v = x != 0;
        s->res = v;
        s->res2 = v;
    }
        s->pc += 2;
        break;
    case 177:
        if (s->pc[1] == 0)
            Equip_ClearSlot0();
        else if (s->pc[1] == 1)
            Equip_ClearSlot1();
        s->pc += 2;
        break;
    case 180:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        IfModel_Open(*a, *b, 0);
        break;
    case 181:
        if (IfModel_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 182:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        IfModel_RequestPack(*a);
        break;
    case 183:
        IfModel_Close();
        s->pc += 1;
        break;
    case 184:
        if (IfModel_IsLoaded())
            return 0;
        s->pc += 1;
        break;
    case 185:
        if (!IfModel_IsMotionDone())
            return 0;
        s->pc += 1;
        break;
    case 186:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        IfModel_Open(*a, *b, *c);
        break;
    case 190:
        Beginning_Open();
        s->pc += 1;
        break;
    case 191:
        if (Beginning_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 192:
        TitleAdvice_Open();
        s->pc += 1;
        break;
    case 193:
        if (TitleAdvice_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 195:
        TriggerGet_Open();
        s->pc += 1;
        break;
    case 196:
        if (TriggerGet_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 197:
        TriggerUse_Open();
        s->pc += 1;
        break;
    case 198:
        if (TriggerUse_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 199:
        SvtSelect_Open();
        s->pc += 1;
        break;
    case 200:
        if (!SvtSelect_IsDone())
            return 0;
        s->pc += 1;
        break;
    case 205:
        EventUI_Open(s->pc[1], 0);
        s->pc += 2;
        break;
    case 206:
        if (!EventUI_IsReady())
            return 0;
        s->pc += 1;
        break;
    case 207:
        EventUI_Close();
        s->pc += 1;
        break;
    case 208: {
        int x = s->pc[1];
        int y = s->pc[2];
        void *o = EventUI_Get();
        if (o)
            EventUI_SetMotion(o, x, y != 0);
    }
        s->pc += 3;
        break;
    case 209: {
        void *o;
        int v = 0;
        o = EventUI_Get();
        if (o)
            v = EventUI_IsMotionDone(o) != 0;
        s->res = v;
        s->res2 = v;
    }
        s->pc += 1;
        break;
    case 210:
        ModeSelect_Open();
        s->pc += 1;
        break;
    case 211:
        if (ModeSelect_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 215:
        Osioki_Open(s->pc[1]);
        s->pc += 2;
        break;
    case 216:
        Osioki_Start();
        s->pc += 1;
        break;
    case 217:
        if (!Osioki_IsReady())
            return 0;
        s->pc += 1;
        break;
    case 218:
        Osioki_SetMode(s->pc[1], s->pc[2], s->pc[3], s->pc[4]);
        s->pc += 5;
        break;
    case 219:
        if (!Osioki_IsModeDone())
            return 0;
        s->pc += 1;
        break;
    case 220:
        r = Osioki_GetChoice();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 221:
        r = Osioki_GetHp();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 222:
        if (s->pc[1] == 0)
            Osioki_StartMotion12();
        else
            Osioki_StartMotion14();
        s->pc += 2;
        break;
    case 223:
        if (!Osioki_IsMotionDone())
            return 0;
        s->pc += 1;
        break;
    case 224:
        Osioki_Damage(s->pc[1]);
        s->pc += 2;
        break;
    case 225:
        if (!Osioki_IsDamageDone())
            return 0;
        s->pc += 1;
        break;
    case 226:
        if (s->pc[1] == 0)
            Osioki_ShowLayouts(0);
        else
            Osioki_ShowLayouts(1);
        s->pc += 2;
        break;
    case 227:
        Osioki_EndEffect();
        s->pc += 1;
        break;
    case 230:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        HuntingGet_Open(*a);
        break;
    case 231:
        if (HuntingGet_IsOpen())
            return 0;
        s->pc += 1;
        break;
    case 232:
        if (!HuntingGet_IsWaiting())
            return 0;
        s->pc += 1;
        break;
    case 233:
        HuntingGet_SetFlag2();
        s->pc += 1;
        break;
    case 234:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Hunting_RequestPack(*a);
        break;
    case 240:
        AreaRoute_Open();
        s->pc += 1;
        break;
    case 241:
        if (AreaRoute_Exists())
            return 0;
        s->pc += 1;
        break;
    case 242:
        if (!AreaRoute_IsFinished())
            return 0;
        s->pc += 1;
        break;
    case 243:
        AreaRoute_Close();
        s->pc += 1;
        break;
    case 244:
        DungeonSelect_Open();
        s->pc += 1;
        break;
    case 245:
        if (DungeonSelect_Get())
            return 0;
        s->pc += 1;
        break;
    case 246:
        if (!EventUI_IsFinished())
            return 0;
        s->pc += 1;
        break;
    case 247:
        SaveMenu_Open(6, -1, -1);
        s->pc += 1;
        break;
    case 248:
        Minimap_RevealAll(BgField_GetMap(), g_GameState.area);
        s->pc += 1;
        break;
    case 249:
        SaveData_SetNameShift(s->pc[1] != 0);
        s->pc += 2;
        break;
    case 250:
        r = Bpt_IsShown();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    }
    return s->pc;
}

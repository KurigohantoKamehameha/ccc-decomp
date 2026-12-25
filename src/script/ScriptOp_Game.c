#include "game/script.h"
#include "game/advice_funcs.h"
#include "game/area_route_funcs.h"
#include "game/area_title_funcs.h"
#include "game/backlog_funcs.h"
#include "game/beginning_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/choice_funcs.h"
#include "game/common_ui_funcs.h"
#include "game/day_end_funcs.h"
#include "game/day_result_funcs.h"
#include "game/dead_end_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/dungeon_select_funcs.h"
#include "game/equip_funcs.h"
#include "game/event_ui_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_over_funcs.h"
#include "game/game_ui_funcs.h"
#include "game/hunting_funcs.h"
#include "game/hunting_get_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/if_model_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/minimap_funcs.h"
#include "game/mission_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/osioki_funcs.h"
#include "game/poem_funcs.h"
#include "game/progress_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/reizyu_leo_funcs.h"
#include "game/render_task.h"
#include "game/save.h"
#include "game/script_funcs.h"
#include "game/save_data_funcs.h"
#include "game/save_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_funcs.h"
#include "game/shop_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/title_advice_funcs.h"
#include "game/title_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/tutorial_funcs.h"

int Bpt_IsShown();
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

int *ScriptOp_Game(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int *p = Script_ReadOpOperand(script, script->pc, &a);
        script->pc = p;
        int offset = *p;
        Bpt_Open((script->base + offset), *a);
        script->pc += 1;
    } break;
    case 1:
        Bpt_IsDone();
        script->pc += 1;
        break;
    case 2:
        Progress_Open(script->pc[1]);
        script->pc += 2;
        break;
    case 3:
        if (!Progress_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 4: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        script->res2 = ((x == 0x35 && y == 10) || (x == 10 && y == 0x35))   ? (script->res = 0)
                       : ((x == 0x36 && y == 11) || (x == 11 && y == 0x36)) ? (script->res = 0)
                       : ((x == 0x37 && y == 12) || (x == 12 && y == 0x37)) ? (script->res = 0)
                       : ((x == 0x38 && y == 41) || (x == 41 && y == 0x38)) ? (script->res = 0)
                       : ((x == 0x39 && y == 0) || (x == 0 && y == 0x39))   ? (script->res = 0)
                       : ((x == 0x3A && y == 1) || (x == 1 && y == 0x3A))   ? (script->res = 0)
                       : ((x == 0x3B && y == 43) || (x == 43 && y == 0x3B)) ? (script->res = 0)
                       : ((x == 0x3C && y == 25) || (x == 25 && y == 0x3C)) ? (script->res = 0)
                       : ((x == 0x3D && y == 2) || (x == 2 && y == 0x3D))   ? (script->res = 0)
                       : ((x == 0x3E && y == 42) || (x == 42 && y == 0x3E)) ? (script->res = 0)
                       : ((x == 0x3F && y == 37) || (x == 37 && y == 0x3F)) ? (script->res = 0)
                       : ((x == 0x40 && y == 33) || (x == 33 && y == 0x40)) ? (script->res = 0)
                       : ((x == 0x41 && y == 36) || (x == 36 && y == 0x41)) ? (script->res = 0)
                                                                            : (script->res = x - y);
    } break;
    case 6:
        Poem_Open();
        script->pc += 1;
        break;
    case 7:
        if (!Poem_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 8:
        Poem_Start(script->pc[1]);
        script->pc += 2;
        break;
    case 9:
        if (Poem_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 10: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int x = *a;
        int offset = *script->pc;
        Choice_SetItem(x, script->base + offset, *b != 0);
        script->pc += 1;
    } break;
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Choice_Prepare((*a));
        break;
    case 12:
        result = Choice_ClearBg();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Choice_Commit((*a));
        break;
    case 14:
        result = Choice_IsDone();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 15:
        CommonUi_ShowNoise(script->pc[1] != 0);
        script->pc += 2;
        break;
    case 16: {
        int v = script->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetNamePlateLayer(v);
    }
        script->pc += 2;
        break;
    case 17: {
        int v = script->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetDialogTextLayer(v);
    }
        script->pc += 2;
        break;
    case 18: {
        int v = script->pc[1];
        if (v > 2)
            v = 2;
        GameUi_SetDialogFrameLayer(v);
    }
        script->pc += 2;
        break;
    case 20: {
        int offset = script->pc[1];
        Backlog_SetCurrentBuffer((script->base + offset));
    }
        script->pc += 2;
        break;
    case 21: {
        int v = Script_Arg(script, script->pc[3]);
        unsigned char flag = 0;
        int *p;
        if (v == 10)
            flag = 1;
        p = script->pc;
        int offset = p[1];
        Backlog_Add((script->base + offset), (script->owner->tasks[p[2]].data), flag);
    }
        script->pc += 4;
        break;
    case 22:
        Backlog_Clear();
        script->pc += 1;
        break;
    case 23:
        Backlog_ClearCurrent();
        script->pc += 1;
        break;
    case 24:
        Backlog_EndBlock(0);
        script->pc += 1;
        break;
    case 25:
        Backlog_EndBlock(1);
        script->pc += 1;
        break;
    case 26:
        DeadEnd_Open(script->pc[1], 0);
        script->pc += 2;
        break;
    case 27:
        if (!DeadEnd_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 28:
        DeadEnd_Open(script->pc[1], 1);
        script->pc += 2;
        break;
    case 29:
        DeadEnd_Open(script->pc[1], 2);
        script->pc += 2;
        break;
    case 30:
        DayResult_LoadAssets();
        DayResult_Finish();
        script->pc += 1;
        break;
    case 31:
        if (!DayResult_GetState())
            return 0;
        script->pc += 1;
        break;
    case 32:
        DayResult_Unload();
        script->pc += 1;
        break;
    case 33:
        DayEnd_Open();
        script->pc += 1;
        break;
    case 34:
        if (!DayEnd_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 35: {
        int v = script->pc[1];
        if (v >= 0 && v < 9) {
            Sg_Open(1, v);
            Sg_Start();
        }
    }
        script->pc += 2;
        break;
    case 36:
        if (!Sg_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 37:
        SgDir_Open(script->pc[1]);
        script->pc += 2;
        break;
    case 38:
        if (!SgDir_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 40:
        MyRoom_Open();
        script->pc += 1;
        break;
    case 41:
        result = MyRoom_IsClosed() != 0;
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 42: {
        void *o;
        result = 0;
        o = MyRoom_Get();
        if (o)
            result = MyRoom_GetResult(o);
        script->res = result;
        script->res2 = result;
    }
        script->pc += 1;
        break;
    case 43: {
        void *o;
        result = 0;
        o = MyRoom_Get();
        if (o)
            result = MyRoom_IsChanged(o) != 0;
        script->res = result;
        script->res2 = result;
    }
        script->pc += 1;
        break;
    case 44: {
        void *o = MyRoom_Get();
        if (o)
            MyRoom_ClearChanged(o);
    }
        script->pc += 1;
        break;
    case 45: {
        int v = script->pc[1];
        void *o = MyRoom_Get();
        if (o)
            MyRoom_SetIconVisible(o, v != 0);
    }
        script->pc += 2;
        break;
    case 46: {
        int x = script->pc[1];
        int y = script->pc[2];
        int z = script->pc[3];
        void *o = MyRoom_Get();
        if (o)
            MyRoom_PlayMotion(o, x, y != 0, z != 0);
    }
        script->pc += 4;
        break;
    case 47: {
        void *o = MyRoom_Get();
        if (o) {
            if (!MyRoom_CheckMotionStop(o))
                return 0;
            script->pc += 1;
        } else {
            script->pc += 1;
        }
    } break;
    case 48:
        MyRoom_Close();
        script->pc += 1;
        break;
    case 49:
        if (!MyRoom_IsReady())
            return 0;
        script->pc += 1;
        break;
    case 50: {
        void *o = SkillIcon_Get();
        if (o)
            SkillIcon_ScriptShow(o);
    }
        script->pc += 1;
        break;
    case 51: {
        void *o = SkillIcon_Get();
        if (o)
            SkillIcon_ScriptHide(o);
    }
        script->pc += 1;
        break;
    case 52:
        DeadEnd_Open(script->pc[1], 3);
        script->pc += 2;
        break;
    case 53:
        DeadEnd_Open(script->pc[1], 4);
        script->pc += 2;
        break;
    case 54:
        Mission_Open(0);
        script->pc += 1;
        break;
    case 55:
        if (!Mission_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 56:
        Mission_Open(1);
        script->pc += 1;
        break;
    case 60:
        script->pc += 1;
        NameEntry_Open();
    case 61:
        if (NameEntry_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 62:
        Reizyu_Open(script->pc[1]);
        script->pc += 2;
    case 63:
        if (!Reizyu_IsDone()) {
            script->pc += 1;
            break;
        }
        return 0;
    case 64:
        Save_SetObjective(script->pc[1]);
        script->pc += 2;
        break;
    case 65:
        Advice_Open();
        script->pc += 1;
        break;
    case 66:
        if (!Advice_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 67:
        StaffRoll_Open();
        script->pc += 1;
        break;
    case 68:
        if (!StaffRoll_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 70:
        DungeonHud_Open();
        script->pc += 1;
        break;
    case 71:
        DungeonHud_Close();
        script->pc += 1;
        break;
    case 72:
        DungeonHud_PlayMotion2();
        script->pc += 1;
        break;
    case 73:
        DungeonHud_PlayMotion3();
        script->pc += 1;
        break;
    case 74:
        DungeonHud_Enable();
        script->pc += 1;
        break;
    case 75:
        DungeonHud_Disable();
        script->pc += 1;
        break;
    case 76:
        DungeonHud_Show();
        script->pc += 1;
        break;
    case 77:
        DungeonHud_Hide();
        script->pc += 1;
        break;
    case 78:
        DungeonHud_LoadMinimap();
        script->pc += 1;
        break;
    case 79:
        DungeonHud_ClearAllMessages();
        script->pc += 1;
        break;
    case 80: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        script->pc = Script_ReadOperand(script, script->pc, &f);
        int textOffset = *b;
        char *n = script->base + textOffset;
        int *q = (int *)(script->base + *d);
        DungeonHud_PushLog(*a, n, *q, *e, *f);
    } break;
    case 81:
        DungeonHud_HideStatus();
        script->pc += 1;
        break;
    case 82:
        DungeonHud_ClearLog();
        script->pc += 1;
        break;
    case 83:
        DungeonHud_SetEnemyFlag(script->pc[1], script->pc[2] != 0);
        script->pc += 3;
        break;
    case 84:
        ReizyuLeo_Open();
        script->pc += 1;
        break;
    case 85:
        if (ReizyuLeo_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 86:
        DungeonHud_ShowStatus();
        script->pc += 1;
        break;
    case 87:
        DungeonHud_ShowMap();
        script->pc += 1;
        break;
    case 88:
        DungeonHud_HideMap();
        script->pc += 1;
        break;
    case 92:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        DungeonMenu_SetArea((*a), (*b));
        break;
    case 100:
        Hunting_LoadAssets();
        script->pc += 1;
        break;
    case 101:
        HuntingHud_Close();
        script->pc += 1;
        break;
    case 103:
        HuntingHud_ClearHidden();
        script->pc += 1;
        break;
    case 104:
        HuntingHud_SetHidden();
        script->pc += 1;
        break;
    case 105:
        AreaTitle_Open(script->pc[1]);
        script->pc += 2;
        break;
    case 106:
        if (AreaTitle_Get())
            return 0;
        script->pc += 1;
        break;
    case 107:
        HuntingHud_Show();
        script->pc += 1;
        break;
    case 108:
        HuntingHud_Hide();
        script->pc += 1;
        break;
    case 110:
        script->pc += 1;
        Shop_Open();
        return 0;
    case 111:
        if (Shop_GetInstance())
            return 0;
        script->pc += 1;
        break;
    case 112:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Shop_RequestPack();
        break;
    case 113:
        Shop_ReleasePack();
        script->pc += 1;
        break;
    case 114:
        DungeonHud_ShowCounters();
        script->pc += 1;
        break;
    case 115:
        DungeonHud_HideCounters();
        script->pc += 1;
        break;
    case 120:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        InfoMatPop_OpenEx((*a), (*b));
        script->pc += 1;
        break;
    case 121:
        if (InfoMatPop_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 122: {
        int v;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        v = InfoMatrix_GetIconState((*a));
        script->res = 0;
        script->res2 = 0;
        switch (v) {
        case 0:
            script->res = 0;
            script->res2 = 0;
            break;
        case 1:
            script->res = 1;
            script->res2 = 1;
            break;
        case 2:
            script->res = 2;
            script->res2 = 2;
            break;
        }
    } break;
    case 123:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        InfoMatPop_Open((*a), (*b));
        break;
    case 124:
        InfoMatrix_Open(0, script->pc[1]);
        script->pc += 2;
        break;
    case 125:
        if (InfoMatrix_Get())
            return 0;
        script->pc += 1;
        break;
    case 130:
        GameOver_LoadAssets();
        script->pc += 1;
        break;
    case 131:
        GameOver_Unload();
        script->pc += 1;
        break;
    case 132:
        result = GameOver_IsDone();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 140:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Tutorial_Open((*a));
        break;
    case 141:
        if (Tutorial_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 142:
        if (!Tutorial_IsLoaded())
            return 0;
        script->pc += 1;
        break;
    case 143:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Tutorial_RequestPack((*a));
        break;
    case 150:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameFlow_StartLoadWait();
        break;
    case 160:
        Title_LoadAssets();
        script->pc += 1;
        break;
    case 161:
        Title_Close();
        script->pc += 1;
        break;
    case 162:
        result = Title_IsDone();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 169:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SaveMenu_Open(2, (*a), (*b));
        break;
    case 170:
        SaveMenu_Open(1, -1, -1);
        script->pc += 1;
        break;
    case 171:
        if (!SaveMenu_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 172:
        SaveMenu_Open(2, -1, -1);
        script->pc += 1;
        break;
    case 173:
        SaveMenu_Open(3, -1, -1);
        script->pc += 1;
        break;
    case 174:
        SaveMenu_Open(2, script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 175:
        SaveMenu_Open(5, -1, -1);
        script->pc += 1;
        break;
    case 176: {
        int v;
        int x = 0;
        if (script->pc[1] == 0)
            x = Equip_GetSlot0();
        else if (script->pc[1] == 1)
            x = Equip_GetSlot1();
        v = x != 0;
        script->res = v;
        script->res2 = v;
    }
        script->pc += 2;
        break;
    case 177:
        if (script->pc[1] == 0)
            Equip_ClearSlot0();
        else if (script->pc[1] == 1)
            Equip_ClearSlot1();
        script->pc += 2;
        break;
    case 180:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        IfModel_Open((*a), (*b), 0);
        break;
    case 181:
        if (IfModel_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 182:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        IfModel_RequestPack((*a));
        break;
    case 183:
        IfModel_Close();
        script->pc += 1;
        break;
    case 184:
        if (IfModel_IsLoaded())
            return 0;
        script->pc += 1;
        break;
    case 185:
        if (!IfModel_IsMotionDone())
            return 0;
        script->pc += 1;
        break;
    case 186:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        IfModel_Open((*a), (*b), (*c));
        break;
    case 190:
        Beginning_Open();
        script->pc += 1;
        break;
    case 191:
        if (Beginning_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 192:
        TitleAdvice_Open();
        script->pc += 1;
        break;
    case 193:
        if (TitleAdvice_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 195:
        TriggerGet_Open();
        script->pc += 1;
        break;
    case 196:
        if (TriggerGet_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 197:
        TriggerUse_Open();
        script->pc += 1;
        break;
    case 198:
        if (TriggerUse_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 199:
        SvtSelect_Open();
        script->pc += 1;
        break;
    case 200:
        if (!SvtSelect_IsDone())
            return 0;
        script->pc += 1;
        break;
    case 205:
        EventUI_Open(script->pc[1], 0);
        script->pc += 2;
        break;
    case 206:
        if (!EventUI_IsReady())
            return 0;
        script->pc += 1;
        break;
    case 207:
        EventUI_Close();
        script->pc += 1;
        break;
    case 208: {
        int x = script->pc[1];
        int y = script->pc[2];
        void *o = EventUI_Get();
        if (o)
            EventUI_SetMotion(o, x, (unsigned char)(y != 0));
    }
        script->pc += 3;
        break;
    case 209: {
        void *o;
        int v = 0;
        o = EventUI_Get();
        if (o)
            v = EventUI_IsMotionDone(o) != 0;
        script->res = v;
        script->res2 = v;
    }
        script->pc += 1;
        break;
    case 210:
        ModeSelect_Open();
        script->pc += 1;
        break;
    case 211:
        if (ModeSelect_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 215:
        Osioki_Open(script->pc[1]);
        script->pc += 2;
        break;
    case 216:
        Osioki_Start();
        script->pc += 1;
        break;
    case 217:
        if (!Osioki_IsReady())
            return 0;
        script->pc += 1;
        break;
    case 218:
        Osioki_SetMode(script->pc[1], script->pc[2], script->pc[3], script->pc[4]);
        script->pc += 5;
        break;
    case 219:
        if (!Osioki_IsModeDone())
            return 0;
        script->pc += 1;
        break;
    case 220:
        result = Osioki_GetChoice();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 221:
        result = Osioki_GetHp();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 222:
        if (script->pc[1] == 0)
            Osioki_StartMotion12();
        else
            Osioki_StartMotion14();
        script->pc += 2;
        break;
    case 223:
        if (!Osioki_IsMotionDone())
            return 0;
        script->pc += 1;
        break;
    case 224:
        Osioki_Damage(script->pc[1]);
        script->pc += 2;
        break;
    case 225:
        if (!Osioki_IsDamageDone())
            return 0;
        script->pc += 1;
        break;
    case 226:
        if (script->pc[1] == 0)
            Osioki_ShowLayouts(0);
        else
            Osioki_ShowLayouts(1);
        script->pc += 2;
        break;
    case 227:
        Osioki_EndEffect();
        script->pc += 1;
        break;
    case 230:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        HuntingGet_Open((*a));
        break;
    case 231:
        if (HuntingGet_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 232:
        if (!HuntingGet_IsWaiting())
            return 0;
        script->pc += 1;
        break;
    case 233:
        HuntingGet_SetFlag2();
        script->pc += 1;
        break;
    case 234:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Hunting_RequestPack((*a));
        break;
    case 240:
        AreaRoute_Open();
        script->pc += 1;
        break;
    case 241:
        if (AreaRoute_Exists())
            return 0;
        script->pc += 1;
        break;
    case 242:
        if (!AreaRoute_IsFinished())
            return 0;
        script->pc += 1;
        break;
    case 243:
        AreaRoute_Close();
        script->pc += 1;
        break;
    case 244:
        DungeonSelect_Open();
        script->pc += 1;
        break;
    case 245:
        if (DungeonSelect_Get())
            return 0;
        script->pc += 1;
        break;
    case 246:
        if (!EventUI_IsFinished())
            return 0;
        script->pc += 1;
        break;
    case 247:
        SaveMenu_Open(6, -1, -1);
        script->pc += 1;
        break;
    case 248:
        Minimap_RevealAll(BgField_GetMap(), g_GameState.area);
        script->pc += 1;
        break;
    case 249:
        SaveData_SetNameShift(script->pc[1] != 0);
        script->pc += 2;
        break;
    case 250:
        result = Bpt_IsShown();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    }
    return script->pc;
}

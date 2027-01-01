#include "game/ref.h"
#include "game/addr.h"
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
#include "game/force_inline.h"

bool Bpt_IsShown();
bool MyRoom_Open();
int MyRoom_Close();
int MyRoom_IsClosed();
int MyRoom_IsReady();
void *MyRoom_Get(void);
int MyRoom_GetResult(void *room);
bool MyRoom_IsChanged(void *room);
int MyRoom_ClearChanged(void *room);
void MyRoom_SetIconVisible(void *o, unsigned char a);
void MyRoom_PlayMotion(void *o, int a, unsigned char b, unsigned char c);
bool MyRoom_CheckMotionStop(void *room);

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE int IsPair(int x, int y, int first, int second)
{
    return (x == first && y == second) || (x == second && y == first);
}

// Thirteen pairs of ids count as the same one; what they number is not proven yet.
FORCE_INLINE void CompareIds(Script *script, int **a, int **b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, a, b);
    int x = **a;
    int y = **b;
    script->res2 = IsPair(x, y, 0x35, 10)   ? (script->res = 0)
                   : IsPair(x, y, 0x36, 11) ? (script->res = 0)
                   : IsPair(x, y, 0x37, 12) ? (script->res = 0)
                   : IsPair(x, y, 0x38, 41) ? (script->res = 0)
                   : IsPair(x, y, 0x39, 0)  ? (script->res = 0)
                   : IsPair(x, y, 0x3A, 1)  ? (script->res = 0)
                   : IsPair(x, y, 0x3B, 43) ? (script->res = 0)
                   : IsPair(x, y, 0x3C, 25) ? (script->res = 0)
                   : IsPair(x, y, 0x3D, 2)  ? (script->res = 0)
                   : IsPair(x, y, 0x3E, 42) ? (script->res = 0)
                   : IsPair(x, y, 0x3F, 37) ? (script->res = 0)
                   : IsPair(x, y, 0x40, 33) ? (script->res = 0)
                   : IsPair(x, y, 0x41, 36) ? (script->res = 0)
                                            : (script->res = x - y);
}

FORCE_INLINE void SetChoiceItem(Script *script, int **a, int **b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, a, b);
    int item = **a;
    int offset = *script->pc;
    Choice_SetItem(item, script->base + offset, **b != 0);
    script->pc += 1;
}

FORCE_INLINE void OpenBpt(Script *script, int **a)
{
    int *pc = Script_ReadOpOperand(script, script->pc, a);
    script->pc = pc;
    int offset = *pc;
    Bpt_Open((Addr)(script->base + offset), **a);
    script->pc += 1;
}

FORCE_INLINE int ReadLayer(Script *script)
{
    int layer = script->pc[1];
    if (layer > 2)
        layer = 2;
    return layer;
}

FORCE_INLINE void AddBacklog(Script *script)
{
    int kind = Script_Arg(script, script->pc[3]);
    unsigned char flag = 0;
    if (kind == 10)
        flag = 1;
    int *pc = script->pc;
    int offset = pc[1];
    Backlog_Add((Addr)(script->base + offset), (int)script->owner->tasks[pc[2]].data, flag);
    script->pc += 4;
}

FORCE_INLINE void OpenSg(Script *script)
{
    int kind = script->pc[1];
    if (kind >= 0 && kind < 9) {
        Sg_Open(1, kind);
        Sg_Start();
    }
    script->pc += 2;
}

FORCE_INLINE void GetMyRoomResult(Script *script)
{
    int result = 0;
    void *room = MyRoom_Get();
    if (room)
        result = MyRoom_GetResult(room);
    SetResult(script, result);
    script->pc += 1;
}

FORCE_INLINE void IsMyRoomChanged(Script *script)
{
    int result = 0;
    void *room = MyRoom_Get();
    if (room)
        result = MyRoom_IsChanged(room) != 0;
    SetResult(script, result);
    script->pc += 1;
}

FORCE_INLINE void ClearMyRoomChanged(Script *script)
{
    void *room = MyRoom_Get();
    if (room)
        MyRoom_ClearChanged(room);
    script->pc += 1;
}

FORCE_INLINE void SetMyRoomIconVisible(Script *script)
{
    int visible = script->pc[1];
    void *room = MyRoom_Get();
    if (room)
        MyRoom_SetIconVisible(room, visible != 0);
    script->pc += 2;
}

FORCE_INLINE void PlayMyRoomMotion(Script *script)
{
    int motion = script->pc[1];
    int tryPlay = script->pc[2];
    int loop = script->pc[3];
    void *room = MyRoom_Get();
    if (room)
        MyRoom_PlayMotion(room, motion, tryPlay != 0, loop != 0);
    script->pc += 4;
}

FORCE_INLINE void ShowSkillIcon(Script *script)
{
    void *icon = (void *)SkillIcon_Get();
    if (icon)
        SkillIcon_ScriptShow((SkillIcon *)icon);
    script->pc += 1;
}

FORCE_INLINE void HideSkillIcon(Script *script)
{
    void *icon = (void *)SkillIcon_Get();
    if (icon)
        SkillIcon_ScriptHide((SkillIcon *)icon);
    script->pc += 1;
}

FORCE_INLINE void GetMatrixIconState(Script *script, int **a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, a);
    int state = InfoMatrix_GetIconState(**a);
    SetResult(script, 0);
    switch (state) {
    case 0:
        SetResult(script, 0);
        break;
    case 1:
        SetResult(script, 1);
        break;
    case 2:
        SetResult(script, 2);
        break;
    }
}

FORCE_INLINE void IsEquipped(Script *script)
{
    Addr equip = 0;
    if (script->pc[1] == 0)
        equip = Equip_GetSlot0();
    else if (script->pc[1] == 1)
        equip = Equip_GetSlot1();
    SetResult(script, equip != 0);
    script->pc += 2;
}

FORCE_INLINE void ClearEquip(Script *script)
{
    if (script->pc[1] == 0)
        Equip_ClearSlot0();
    else if (script->pc[1] == 1)
        Equip_ClearSlot1();
    script->pc += 2;
}

FORCE_INLINE void SetEventUIMotion(Script *script)
{
    int motion = script->pc[1];
    int on = script->pc[2];
    void *ui = (void *)EventUI_Get();
    if (ui)
        EventUI_SetMotion((EventUI *)ui, motion, (unsigned char)(on != 0));
    script->pc += 3;
}

FORCE_INLINE void IsEventUIMotionDone(Script *script)
{
    int done = 0;
    void *ui = (void *)EventUI_Get();
    if (ui)
        done = EventUI_IsMotionDone((EventUI *)ui) != 0;
    SetResult(script, done);
    script->pc += 1;
}

FORCE_INLINE void StartOsiokiMotion(Script *script)
{
    if (script->pc[1] == 0)
        Osioki_StartMotion12();
    else
        Osioki_StartMotion14();
    script->pc += 2;
}

FORCE_INLINE void ShowOsiokiLayouts(Script *script)
{
    if (script->pc[1] == 0)
        Osioki_ShowLayouts(0);
    else
        Osioki_ShowLayouts(1);
    script->pc += 2;
}

int *ScriptOp_Game(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        OpenBpt(script, &a);
        break;
    case 1:
        Bpt_Close();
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
    case 4:
        CompareIds(script, &a, &b);
        break;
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
    case 10:
        SetChoiceItem(script, &a, &b);
        break;
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Choice_Prepare(*a);
        break;
    case 12:
        SetResult(script, Choice_ClearBg());
        script->pc += 1;
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Choice_Commit(*a);
        break;
    case 14:
        SetResult(script, Choice_IsDone());
        script->pc += 1;
        break;
    case 15:
        CommonUi_ShowNoise(script->pc[1] != 0);
        script->pc += 2;
        break;
    case 16:
        GameUi_SetNamePlateLayer(ReadLayer(script));
        script->pc += 2;
        break;
    case 17:
        GameUi_SetDialogTextLayer(ReadLayer(script));
        script->pc += 2;
        break;
    case 18:
        GameUi_SetDialogFrameLayer(ReadLayer(script));
        script->pc += 2;
        break;
    case 20: {
        int offset = script->pc[1];
        Backlog_SetCurrentBuffer((Addr)(script->base + offset));
        script->pc += 2;
        break;
    }
    case 21:
        AddBacklog(script);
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
    case 35:
        OpenSg(script);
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
        SetResult(script, MyRoom_IsClosed() != 0);
        script->pc += 1;
        break;
    case 42:
        GetMyRoomResult(script);
        break;
    case 43:
        IsMyRoomChanged(script);
        break;
    case 44:
        ClearMyRoomChanged(script);
        break;
    case 45:
        SetMyRoomIconVisible(script);
        break;
    case 46:
        PlayMyRoomMotion(script);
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
        break;
    }
    case 48:
        MyRoom_Close();
        script->pc += 1;
        break;
    case 49:
        if (!MyRoom_IsReady())
            return 0;
        script->pc += 1;
        break;
    case 50:
        ShowSkillIcon(script);
        break;
    case 51:
        HideSkillIcon(script);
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
        // Falls through: the same command also waits.
    case 61:
        if (NameEntry_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 62:
        Reizyu_Open(script->pc[1]);
        script->pc += 2;
        // Falls through as above.
    case 63:
        if (!Reizyu_IsOpen()) {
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
        char *text = script->base + textOffset;
        int *value = (int *)(script->base + *d);
        DungeonHud_PushLog(*a, text, *value, *e, *f);
        break;
    }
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
        if (ReizyuLeo_IsOpen())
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
        DungeonMenu_SetArea(*a, *b);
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
        InfoMatPop_OpenEx(*a, *b);
        script->pc += 1;
        break;
    case 121:
        if (InfoMatPop_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 122:
        GetMatrixIconState(script, &a);
        break;
    case 123:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        InfoMatPop_Open(*a, *b);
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
        SetResult(script, GameOver_IsDone());
        script->pc += 1;
        break;
    case 140:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Tutorial_Open(*a);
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
        Tutorial_RequestPack(*a);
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
        SetResult(script, Title_IsDone());
        script->pc += 1;
        break;
    case 169:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SaveMenu_Open(2, *a, *b);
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
    case 176:
        IsEquipped(script);
        break;
    case 177:
        ClearEquip(script);
        break;
    case 180:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        IfModel_Open(*a, *b, 0);
        break;
    case 181:
        if (IfModel_IsOpen())
            return 0;
        script->pc += 1;
        break;
    case 182:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        IfModel_RequestPack(*a);
        break;
    case 183:
        IfModel_Close();
        script->pc += 1;
        break;
    case 184:
        if (IfModel_IsLoading())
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
        IfModel_Open(*a, *b, *c);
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
    case 208:
        SetEventUIMotion(script);
        break;
    case 209:
        IsEventUIMotionDone(script);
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
        SetResult(script, Osioki_GetChoice());
        script->pc += 1;
        break;
    case 221:
        SetResult(script, Osioki_GetHp());
        script->pc += 1;
        break;
    case 222:
        StartOsiokiMotion(script);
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
        ShowOsiokiLayouts(script);
        break;
    case 227:
        Osioki_EndEffect();
        script->pc += 1;
        break;
    case 230:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        HuntingGet_Open(*a);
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
        Hunting_RequestPack(*a);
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
        Minimap_RevealAll((Minimap *)BgField_GetMap(), g_GameState.area);
        script->pc += 1;
        break;
    case 249:
        SaveData_SetNameShift(script->pc[1] != 0);
        script->pc += 2;
        break;
    case 250:
        SetResult(script, Bpt_IsShown());
        script->pc += 1;
        break;
    }
    return script->pc;
}

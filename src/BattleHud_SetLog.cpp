#include "game/layout.h"
#include "game/battle_hud.h"
struct Side;
extern "C" void BattleSide_Ctor(Side *);
extern "C" void BattleSide_Dtor(Side *, int);

struct Side {
    int w[67];

    Side() { BattleSide_Ctor(this); }

    ~Side() { BattleSide_Dtor(this, 2); }
};

extern "C" {
extern const char s_chain_pc[1], s_chain_no_pc[1], s_chain_enm[1], s_chain_no_enm[1], s_log_enm_bg[1], s_cmd_enm_00[1],
    s_cmd_pc_00[1], s_cmd_pc_01[1], s_cmd_enm_01[1], s_log_pc_bg[1];
extern int g_LayoutHidden;
void Layout_ClearFlags(Layout *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_SetPartNamed(Layout *, const char *, int);
int Battle_GetActionIdx(void);
Side Battle_GetSide(int);
bool BattleCmd_IsAttack(int);
bool BattleCmd_IsBreak(int);
bool BattleCmd_IsGuard(int);
bool BattleCmd_IsSkill(int);
bool BattleCmd_IsHougu(int);
}

extern "C" void BattleHud_SetLog(BattleHud *hud, int who, bool hide)
{
    Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
    int ta = -1, tb = -1;
    if (hide) {
        if (who == 0) {
            Layout_ShowPartNamed(&hud->helpLayout, s_log_enm_bg, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, 0x1F400C6);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, 0x1F40098);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, -1);
        } else if (who == 1) {
            Layout_ShowPartNamed(&hud->helpLayout, s_log_pc_bg, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, 0x1F400C7);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, 0x1F40098);
        }
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
    } else {
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, 0x1F400C6);
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, 0x1F400C7);
        int turn = Battle_GetActionIdx();
        Side a = Battle_GetSide(0);
        int id = a.w[turn];
        if (BattleCmd_IsAttack(id))
            ta = 0x1F40099;
        else if (BattleCmd_IsBreak(id))
            ta = 0x1F40093;
        else if (BattleCmd_IsGuard(id))
            ta = 0x1F40094;
        else if (BattleCmd_IsSkill(id))
            ta = 0x1F400A5;
        else if (BattleCmd_IsHougu(id))
            ta = 0x1F40097;
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, ta);
        Side b = Battle_GetSide(1);
        int id2 = b.w[turn];
        if (BattleCmd_IsAttack(id2))
            tb = 0x1F40099;
        else if (BattleCmd_IsBreak(id2))
            tb = 0x1F40093;
        else if (BattleCmd_IsGuard(id2))
            tb = 0x1F40094;
        else if (BattleCmd_IsSkill(id2))
            tb = 0x1F400A5;
        else if (BattleCmd_IsHougu(id2))
            tb = 0x1F40097;
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, tb);
        if (who == 0) {
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
        } else if (who == 1) {
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        }
    }
}

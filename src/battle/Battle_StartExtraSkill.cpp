#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/hud_help_funcs.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern const char s_skl_name_pc[1], s_skl_name_enm[1];
}

inline void Learn(Battle *battle, int id, bool on)
{
    if (id != -1) {
        Battle_StartSkill((g_Battle), on, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud *battleHud = battle->hud;
        BattleHud_SetHelpText(battleHud, (int)ChaData_Text1(id), (void *)diff);
        for (int i = 0; i < 2; i++) {
            if (battle->hud->GetSlot(i)->state != -1 && battle->hud->GetSlot(i)->chain != -1)
                battle->hud->CloseChain(i);
        }
    }
}

void Battle_StartExtraSkill(Battle *view)
{
    int id = 0x161;
    Learn(view, id, 1);
    BattleUnit **units = view->units;
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *unit = units[1];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    Battle_SetChain(view, 0);
    view->winFlags = 0;
    view->side[0].chainPos = 0;
    view->side[0].chainCount = 0;
    view->side[1].chainPos = 0;
    view->side[1].chainCount = 0;
    if (view->actionIdx == 0)
        view->hud->ShowTurn(1, 0, 0);
    else
        view->hud->ShowTurn(view->actionIdx + 1, 0, 0);
    view->timeFlags |= 4;
    BattleHud *hud = view->hud;
    if (hud && hud->helpFrame < 0) {
        int side = -1;
        int res = -1;
        if (view->HasState(0x100)) {
            side = 1;
            res = 0x1F400C8;
        }
        if (side != -1 && res != -1) {
            int k = 4;
            HudHelp_Set((HudHelp *)&hud->helpFrame, k, side, res);
            if (side == 0) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_pc, view->hud->helpPart);
            } else if (side == 1) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_enm, view->hud->helpPart);
            }
        }
    }
}

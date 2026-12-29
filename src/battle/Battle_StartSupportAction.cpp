#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/hud_help_funcs.h"
#include "game/layout_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/var_funcs.h"
extern "C" {
struct BattleHudView : BattleHud {
    int *Bp() { return &helpFrame; }

    inline int Cc(int i)
    {
        HudSlot *p = logSlots;
        return p[i].d;
    }
};

extern char s_skl_name_pc[1], s_skl_name_enm[1];

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline bool On(Battle *battle)
{
    return (battle->stateFlags & 8) != 0;
}

inline ActionSource GetSupport(Battle *battle, int i)
{
    return battle->side[i].support;
}

void Battle_StartSupportAction(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        BattleUnit *unit = At(battle->units, i);
        if (unit) {
            if (i == 0)
                BattleUnit_Show(unit, 1, 4, 0);
            if (i >= 2 && i < 4)
                Battle_PlaceSupportUnit(battle, i);
            unit->hitCount = 0;
            unit->damageTotal = 0;
            unit->hitFlags = 0;
        }
    }
    BattleUnit *unit, *n2;
    for (int i = 0; i < 2; i++) {
        unit = At(battle->units, i);
        BattleUnit *master = unit->master;
        if (master) {
            int id = master->side;
            int other = i == 0;
            if (battle->side[i].supportAction == battle->actionIdx) {
                int done = 0;
                if (i == 1)
                    Battle_ClearExtraSkillAt(battle, battle->actionIdx);
                int c = battle->side[i].support.kind;
                if (c >= 0 && c < 2) {
                    if (c == 0 && i == 0)
                        Var_CountItemUse(1);
                    else if (c == 1 && i == 0)
                        Var_AddClamp(0x51, 1, 0, 0x98967F);
                    Battle_StartSupport(battle, id, battle->side[i].support);
                    if (battle->side[i].support.kind == 1 && SkillData_Get1A(battle->side[i].support.skill)) {
                        BattleHudView *battleHud = ((BattleHudView *)battle->hud);
                        if (battleHud->Cc(other) != -1) {
                            battleHud->logSlots[other].b = (-1);
                            battleHud->logSlots[other].c = 0;
                            battleHud->logSlots[other].d = 2;
                            Battle_SetChain(battle, 0);
                            battle->winFlags = 0;
                            battle->side[other].chainPos = 0;
                            battle->side[other].chainCount = 0;
                            battle->judgeResult = -1;
                        }
                    }
                    done = 1;
                    battle->side[i].support.kind = -1;
                }
                if (done) {
                    BattleUnit_Hold(At(battle->units, id), -1, 3, 0);
                    battle->supportSide = i;
                    break;
                }
            }
        }
    }
    BattleHudView *battleHud = ((BattleHudView *)battle->hud);
    if (battleHud && battleHud->helpFrame < 0) {
        if (On(battle)) {
            int i = battle->supportSide;
            int part = -1;
            const ActionSource &source = GetSupport(battle, i);
            if (source.category >= 0 && source.item >= 0)
                part = 0x1F400CE;
            else if (source.skill >= 0)
                part = 0x1F400CA;
            if (i != -1 && part != -1) {
                int kind = 3;
                HudHelp_Set((HudHelp *)&battleHud->helpFrame, kind, i, part);
                if (i == 0) {
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc, 1);
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm, 0);
                    Layout_SetPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc,
                        ((BattleHudView *)battle->hud)->helpPart);
                } else if (i == 1) {
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm, 1);
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc, 0);
                    Layout_SetPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm,
                        ((BattleHudView *)battle->hud)->helpPart);
                }
            }
        }
    }
}
}

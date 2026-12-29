#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/cha_data_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/hud_help_funcs.h"
#include "game/libc_funcs.h"
#include "game/var_funcs.h"
#include "game/battle_funcs.h"
#include "game/layout_funcs.h"
#include "game/battle_action_funcs.h"
#include "game/story_vars.h"

struct BattleView : Battle {
    int W() const { return skillSide; }
};

extern "C" {
extern char s_skl_name_pc[1], s_skl_name_enm[1];
int Chara_GetSkill(int, int, int, int);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline bool Fl(BattleUnit *unit, int m)
{
    return (unit->condFlags & m) != 0;
}

int Battle_StartUnitAction(BattleView *view, int idx, int arg)
{
    BattleUnit *unit = At(view->units, idx);
    int res = 0;
    BattleUnit *t;
    view->skillSide = -1;
    view->f458 = 0;
    if (BattleAction_IsSkill(view->side[idx].action) || view->side[idx].action == 0x1F) {
        view->side[idx].chainPos = 0;
        view->side[idx].chainCount = 0;
        Battle_SetChain(view, 0);
        int r;
        if (view->side[idx].action == 0x1F) {
            r = Chara_GetSkill((int)unit->actor, 10, 1, 0);
            if (idx == 0)
                Var_AddClamp(VAR_HOUGU_USED, 1, 0, 0x98967F);
            view->f458 = 1;
        } else {
            int kd = BattleAction_GetSkillSlot(view->side[idx].action);
            r = Chara_GetSkill((int)unit->actor, kd, 1, 0);
            if (idx == 0)
                Var_AddClamp(VAR_SKILLS_USED, 1, 0, 0x98967F);
        }
        Battle_StartSkill((BattleView *)g_Battle, idx, r);
        view->unitFlags[idx] |= 1;
        if (!Battle_IsSkillClashFor(idx, 1)) {
            char *t = ChaData_Text0(r);
            bool diff = strcmp(t, ChaData_Text1(r)) != 0;
            BattleHud_SetHelpText((BattleHud *)view->hud, (int)ChaData_Text1(r), (void *)diff);
        }
        view->side[idx].skillUsed[view->actionIdx] = 1;
        view->skillSide = idx;
    } else {
        int fl = view->unitFlags[idx];
        int cmd;
        int w = fl & 0x20;
        bool go = false;
        if (w)
            go = true;
        else if (view->helpKinds[idx] == 0)
            go = true;
        if (go) {
            bool x;
            if (Fl(unit, 0x10) && !(fl & 8))
                x = true;
            else
                x = false;
            bool y = true;
            if (arg != 0)
                y = w == 0;
            cmd = view->side[idx].action;
            if (x && y && cmd == 8) {
                int e = idx == 0;
                int ck = view->side[e].action;
                t = At(view->units, e);
                int v = Battle_GetActionTime(ck, (unsigned int *)t->actionTimes);
                switch ((view->side[idx].chainPos - 1) % 3) {
                case 1:
                    view->unitFlags[idx] |= 0x20;
                    view->helpKinds[idx] = v + 9;
                    break;
                case 2:
                    view->unitFlags[idx] |= 0x20;
                    view->helpKinds[idx] = v + 9;
                    break;
                }
                cmd = view->side[idx].action;
                view->side[idx].action = cmd;
            }
            res = Battle_SetUnitAction(view, idx, view->side[idx].action, 1, x, y);
        }
    }
    BattleHud *battleHud = (BattleHud *)view->hud;
    if (battleHud && battleHud->helpFrame < 0) {
        int who = -1;
        int part = -1;
        int on = 0;
        if (view->f458) {
            who = view->W();
            part = 0x1F400C9;
            on = 1;
        } else {
            who = view->W();
            part = 0x1F400C8;
        }
        if (who != -1 && part != -1) {
            HudHelp_Set((HudHelp *)&battleHud->helpFrame, on != 0, who, part);
            if (who == 0) {
                Layout_ShowPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_pc, 1);
                Layout_ShowPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_enm, 0);
                Layout_SetPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_pc,
                    ((BattleHud *)view->hud)->helpPart);
            } else if (who == 1) {
                Layout_ShowPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_enm, 1);
                Layout_ShowPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_pc, 0);
                Layout_SetPartNamed((Layout *)(&((BattleHud *)view->hud)->helpLayout.mob), s_skl_name_enm,
                    ((BattleHud *)view->hud)->helpPart);
            }
        }
    }
    return res;
}
}

#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
struct BattleView : Battle {
    int W() const { return skillSide; }
};



extern "C" void HudHelp_Set(int *, int, int, int);
extern "C" {





extern char s_skl_name_pc[1], s_skl_name_enm[1];
int BattleAction_IsSkill(int); int BattleAction_GetSkillSlot(int); void Battle_SetChain(BattleView *, int);
int Chara_GetSkill(int, int, int, int); int Var_AddClamp(int, int, int, int);
void Battle_StartSkill(BattleView *, int, int); int Battle_IsSkillClashFor(int, int);
char *ChaData_Text0(int); char *ChaData_Text1(int); int strcmp(const char *, const char *);
void BattleHud_SetHelpText(BattleHud *, char *, bool); int Battle_GetActionTime(int, int);
int Battle_SetUnitAction(BattleView *, int, int, int, bool, bool);
void Layout_ShowPartNamed(void *, char *, int); void Layout_SetPartNamed(void *, char *, int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Fl(BattleUnit *u, int m) { return (u->condFlags & m) != 0; }
int Battle_StartUnitAction(BattleView *b, int idx, int arg)
{
    BattleUnit *u = At(b->units, idx);
    int res = 0; BattleUnit *t;
    b->skillSide = -1; b->f458 = 0;
    if (BattleAction_IsSkill(b->side[idx].fBC) || b->side[idx].fBC == 0x1F) {
        b->side[idx].chainPos = 0;
        b->side[idx].chainCount = 0;
        Battle_SetChain(b, 0);
        int r;
        if (b->side[idx].fBC == 0x1F) {
            r = Chara_GetSkill((int)u->actor, 10, 1, 0);
            if (idx == 0) Var_AddClamp(0x29, 1, 0, 0x98967F);
            b->f458 = 1;
        } else {
            int kd = BattleAction_GetSkillSlot(b->side[idx].fBC); r = Chara_GetSkill((int)u->actor, kd, 1, 0);
            if (idx == 0) Var_AddClamp(0x2B, 1, 0, 0x98967F);
        }
        Battle_StartSkill(((BattleView *)g_Battle), idx, r);
        b->unitFlags[idx] |= 1;
        if (!Battle_IsSkillClashFor(idx, 1)) {
            char *t = ChaData_Text0(r); bool diff = strcmp(t, ChaData_Text1(r)) != 0;
            BattleHud_SetHelpText((BattleHud *)b->hud, ChaData_Text1(r), diff);
        }
        b->side[idx].skillUsed[b->actionIdx] = 1;
        b->skillSide = idx;
    } else {
        int fl = b->unitFlags[idx]; int cmd; int w = fl & 0x20;
        bool go = false; if (w) go = true; else if (b->helpKinds[idx] == 0) go = true;
        if (go) {
            bool x; if (Fl(u, 0x10) && !(fl & 8)) x = true; else x = false;
            bool y = true; if (arg != 0) y = w == 0;
            cmd = b->side[idx].fBC; if (x && y && cmd == 8) {
                int e = idx == 0;
                int ck = b->side[e].fBC; t = At(b->units, e); int v = Battle_GetActionTime(ck, t->f1138);
                switch ((b->side[idx].chainPos - 1) % 3) {
                case 1: b->unitFlags[idx] |= 0x20; b->helpKinds[idx] = v + 9; break;
                case 2: b->unitFlags[idx] |= 0x20; b->helpKinds[idx] = v + 9; break;
                }
                cmd = b->side[idx].fBC; b->side[idx].fBC = cmd;
            }
            res = Battle_SetUnitAction(b, idx, b->side[idx].fBC, 1, x, y);
        }
    }
    BattleHud *h = (BattleHud *)b->hud;
    if (h && h->f720 < 0) { int who = -1; int part = -1; int on = 0; if (b->f458) { who = b->W(); part = 0x1F400C9; on = 1; } else { who = b->W(); part = 0x1F400C8; } if (who != -1 && part != -1) { HudHelp_Set(&h->f720, on != 0, who, part);
            if (who == 0) {
                Layout_ShowPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_pc, 1);
                Layout_ShowPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_enm, 0);
                Layout_SetPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_pc, ((BattleHud *)b->hud)->f728);
            } else if (who == 1) {
                Layout_ShowPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_enm, 1);
                Layout_ShowPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_pc, 0);
                Layout_SetPartNamed(&((BattleHud *)b->hud)->helpLayout.mob, s_skl_name_enm, ((BattleHud *)b->hud)->f728);
            }
        }
    }
    return res;
}
}

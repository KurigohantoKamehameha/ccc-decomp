#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

struct BattleHudView : BattleHud {
    void Show(bool on, int kind, int part);

    bool Neg() const { return helpFrame < 0; }
};

extern const char s_skl_name_pc_2[1], s_skl_name_enm_2[1];
int Chara_GetSkill(int, int, bool, int);
void Battle_StartSkill(Battle *, int, int);
char *ChaData_Text0(int);
char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void BattleHud_SetHelpText(BattleHudView *, char *, int);
void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_DeleteEffects(BattleUnit *, int);
void HudHelp_Set(int *, bool, int, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);

inline void BattleHudView::Show(bool on, int kind, int part)
{
    HudHelp_Set(&helpFrame, on, kind, part);
}
}

inline void Bar(BattleHudView *h, bool k, int i, int p)
{
    HudHelp_Set(&h->helpFrame, k, i, p);
}

inline void Bar(BattleHudView *h, int i, int p)
{
    HudHelp_Set(&h->helpFrame, 1, i, p);
}

extern "C" {
void Battle_StartFoeHougu(Battle *battle)
{
    BattleUnit **units = battle->units;
    int id = Chara_GetSkill(((int)units[1]->actor), 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        int diff = 0 != strcmp(ChaData_Text0(id), ChaData_Text1(id));
        BattleHud_SetHelpText(((BattleHudView *)battle->hud), ChaData_Text1(id), diff);
    }
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *u = units[0];
    u->stunTurns = 0;
    BattleUnit_DeleteEffects(u, 4);
    u = units[1];
    u->stunTurns = 0;
    BattleUnit_DeleteEffects(u, 4);
    BattleHudView *hud = ((BattleHudView *)battle->hud);
    if (hud && hud->helpFrame < 0) {
        int kind = battle->skillSide;
        bool on = 1;
        HudHelp_Set(&hud->helpFrame, on, kind, 0x1F400C9);
        if (kind == 0) {
            Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2, 1);
            Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2, 0);
            Layout_SetPartNamed(
                &((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2, ((BattleHudView *)battle->hud)->helpPart);
        } else if (kind == 1) {
            Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2, 1);
            Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2, 0);
            Layout_SetPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2,
                ((BattleHudView *)battle->hud)->helpPart);
        }
    }
}
}

#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

struct BattleView : Battle {
    bool Has(int f) { return (stateFlags & f) != 0; }
};

extern "C" {
struct BattleHudView;
void Battle_StartSkill(BattleView *, bool, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void BattleHud_SetHelpText(BattleHudView *, const char *, int);

void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_DeleteEffects(BattleUnit *, int);
void Battle_SetChain(BattleView *, int);
void HudHelp_Set(void *, int, int, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
extern const char s_skl_name_pc[1], s_skl_name_enm[1];
}

struct BattleHudView : BattleHud {
    void Go(int k, int side, int res) { HudHelp_Set(&helpFrame, k, side, res); }

    void Turn(int n)
    {
        logLevel = n;
        logFrame = 0;
        logId = 0;
    }

    int D(int i) { return logSlots[i].d; }

    int A(int i) { return logSlots[i].a; }

    HudSlot *At(int i)
    {
        HudSlot *s = logSlots;
        s += i;
        return s;
    }

    bool Busy(int i) { return logSlots[i].d != -1 && logSlots[i].a != -1; }

    void Set(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    void Show(int side, int res)
    {
        if (side != -1 && res != -1) {
            HudHelp_Set(&helpFrame, 4, side, res);
            if (side == 0) {
                Layout_ShowPartNamed(&helpLayout, s_skl_name_pc, 1);
            }
        }
    }
};

inline void Learn(BattleView *b, int id, bool on)
{
    if (id != -1) {
        Battle_StartSkill(((BattleView *)g_Battle), on, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHudView *h = ((BattleHudView *)b->hud);
        BattleHud_SetHelpText(h, ChaData_Text1(id), diff);
        for (int i = 0; i < 2; i++) {
            if (((BattleHudView *)b->hud)->At(i)->d != -1 && ((BattleHudView *)b->hud)->At(i)->a != -1)
                ((BattleHudView *)b->hud)->Set(i);
        }
    }
}

extern "C" void Battle_StartExtraSkill(BattleView *view)
{
    int id = 0x161;
    Learn(view, id, 1);
    BattleUnit **units = view->units;
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *u = units[1];
    u->stunTurns = 0;
    BattleUnit_DeleteEffects(u, 4);
    Battle_SetChain(view, 0);
    view->winFlags = 0;
    view->side[0].chainPos = 0;
    view->side[0].chainCount = 0;
    view->side[1].chainPos = 0;
    view->side[1].chainCount = 0;
    if (view->actionIdx == 0)
        ((BattleHudView *)view->hud)->Turn(1);
    else
        ((BattleHudView *)view->hud)->Turn(view->actionIdx + 1);
    view->timeFlags |= 4;
    BattleHudView *hud = ((BattleHudView *)view->hud);
    if (hud && hud->helpFrame < 0) {
        int side = -1;
        int res = -1;
        if (view->Has(0x100)) {
            side = 1;
            res = 0x1F400C8;
        }
        if (side != -1 && res != -1) {
            int k = 4;
            HudHelp_Set(&hud->helpFrame, k, side, res);
            if (side == 0) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_pc, ((BattleHudView *)view->hud)->helpPart);
            } else if (side == 1) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_enm, ((BattleHudView *)view->hud)->helpPart);
            }
        }
    }
}

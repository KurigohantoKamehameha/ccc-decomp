#include "game/battle.h"
struct BattleView : Battle {
    void Clear(unsigned int m) { stateFlags &= ~m; }
};








extern "C" {
struct Flags { unsigned int v; void Clear(unsigned int m) { v &= ~m; } };



int BattleUnit_IsActionDone(BattleUnit *);
void BattleHud_SetHelpText(struct BattleHud *, int, int);
int Battle_CheckDown(BattleView *, int);
int Battle_HasRevive(BattleView *);
void Battle_StartRevive(BattleView *);
int Battle_HasFoeSkill10(BattleView *);
void Battle_StartFoeSkill10(BattleView *);
int Battle_IsHouguFieldOver(BattleView *);
void Battle_StartHouguFieldEnd(BattleView *);
int Battle_NextAction(BattleView *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int Battle_UpdateExtraAttack(BattleView *view)
{
    int r = 0;
    BattleUnit *unit = At(view->units, view->extraAttacker);
    if (unit && BattleUnit_IsActionDone(unit)) {
        view->extraAttacker = -1;
        BattleHud_SetHelpText(view->hud, 0, 0);
        if (!Battle_CheckDown(view, 0)) {
            view->Clear(4);
            view->Clear(0x80);
            if (Battle_HasRevive(view)) {
                view->stateFlags |= 0x20;
                Battle_StartRevive(view);
            } else if (Battle_HasFoeSkill10(view)) {
                view->stateFlags |= 0x40;
                Battle_StartFoeSkill10(view);
            } else if (Battle_IsHouguFieldOver(view)) {
                view->stateFlags |= 0x10;
                Battle_StartHouguFieldEnd(view);
            } else
                r = Battle_NextAction(view);
        }
    }
    return r;
}
}

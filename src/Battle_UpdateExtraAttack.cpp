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
int Battle_UpdateExtraAttack(BattleView *b)
{
    int r = 0;
    BattleUnit *unit = At(b->units, b->extraAttacker);
    if (unit && BattleUnit_IsActionDone(unit)) {
        b->extraAttacker = -1;
        BattleHud_SetHelpText(b->hud, 0, 0);
        if (!Battle_CheckDown(b, 0)) {
            b->Clear(4);
            b->Clear(0x80);
            if (Battle_HasRevive(b)) {
                b->stateFlags |= 0x20;
                Battle_StartRevive(b);
            } else if (Battle_HasFoeSkill10(b)) {
                b->stateFlags |= 0x40;
                Battle_StartFoeSkill10(b);
            } else if (Battle_IsHouguFieldOver(b)) {
                b->stateFlags |= 0x10;
                Battle_StartHouguFieldEnd(b);
            } else
                r = Battle_NextAction(b);
        }
    }
    return r;
}
}

#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"

struct BattleView : Battle {
    void Clear(unsigned int m) { stateFlags &= ~m; }
};

extern "C" {
inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

int Battle_UpdateExtraAttack(BattleView *view)
{
    int r = 0;
    BattleUnit *unit = At(((BattleView *)view)->units, ((BattleView *)view)->extraAttacker);
    if (unit && BattleUnit_IsActionDone(unit)) {
        ((BattleView *)view)->extraAttacker = -1;
        BattleHud_SetHelpText(((BattleView *)view)->hud, 0, 0);
        if (!Battle_CheckDown((BattleView *)view, 0)) {
            ((BattleView *)view)->Clear(4);
            ((BattleView *)view)->Clear(0x80);
            if (Battle_HasRevive((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x20;
                Battle_StartRevive((BattleView *)view);
            } else if (Battle_HasFoeSkill10((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x40;
                Battle_StartFoeSkill10((BattleView *)view);
            } else if (Battle_IsHouguFieldOver((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x10;
                Battle_StartHouguFieldEnd((BattleView *)view);
            } else
                r = Battle_NextAction((BattleView *)view);
        }
    }
    return r;
}
}

#include "game/battle.h"

extern "C" {
int BattleUnit_IsActionDone(BattleUnit *);
int Battle_CheckDown(Battle *, void *);
void BattleHud_SetHelpText(int, void *, void *);
int Battle_HasRevive(Battle *);
void Battle_StartRevive(Battle *);

int Battle_UpdateExtraSkill(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText((int)battle->hud, 0, 0);
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= 0x20;
            Battle_StartRevive(battle);
        } else {
            battle->stateFlags &= ~0x100;
            battle->stateFlags |= 1;
        }
    }
    return r;
}
}

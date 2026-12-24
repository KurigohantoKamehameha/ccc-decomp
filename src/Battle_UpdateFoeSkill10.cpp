#include "game/battle.h"

extern "C" {
extern int BattleUnit_IsActionDone(void *), Battle_CheckDown(Battle *, void *);
extern void BattleHud_SetHelpText(void *, void *, void *);
extern int Battle_HasRevive(Battle *), Battle_IsHouguFieldOver(Battle *), Battle_NextAction(Battle *);
extern void Battle_StartRevive(Battle *), Battle_StartHouguFieldEnd(Battle *);

int Battle_UpdateFoeSkill10(Battle *battle)
{
    int result = 0;
    void **units = (void **)battle->units;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        battle->stateFlags &= ~0x40u;
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= 0x20;
            Battle_StartRevive(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= 0x10;
            Battle_StartHouguFieldEnd(battle);
        } else {
            result = Battle_NextAction(battle);
        }
    }
    return result;
}
}

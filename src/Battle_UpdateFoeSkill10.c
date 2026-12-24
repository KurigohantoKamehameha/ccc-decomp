#include "game/battle.h"

extern int BattleUnit_IsActionDone(void *), Battle_CheckDown(Battle *, void *);
extern void BattleHud_SetHelpText(void *, void *, void *);
extern int Battle_HasRevive(Battle *), Battle_IsHouguFieldOver(Battle *), Battle_NextAction(Battle *);
extern void Battle_StartRevive(Battle *), Battle_StartHouguFieldEnd(Battle *);
int Battle_UpdateFoeSkill10(Battle *b)
{
    int result = 0;
    void **units = b->units;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(b, 0)) {
        BattleHud_SetHelpText(b->hud, 0, 0);
        b->stateFlags &= ~0x40u;
        if (Battle_HasRevive(b)) {
            b->stateFlags |= 0x20;
            Battle_StartRevive(b);
        } else if (Battle_IsHouguFieldOver(b)) {
            b->stateFlags |= 0x10;
            Battle_StartHouguFieldEnd(b);
        } else {
            result = Battle_NextAction(b);
        }
    }
    return result;
}

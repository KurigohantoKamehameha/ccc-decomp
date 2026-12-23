#include "game/battle.h"

extern int BattleUnit_IsActionDone(void *), Battle_CheckDown(Battle *, void *);
extern void BattleHud_SetHelpText(void *, void *, void *);
extern int Battle_HasRevive(Battle *), func_08838304(Battle *), Battle_NextAction(Battle *);
extern void Battle_StartRevive(Battle *), func_08838358(Battle *);
int func_08838CCC(Battle *b)
{
    int result = 0;
    void **units = b->units;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(b, 0)) {
        BattleHud_SetHelpText(b->hud, 0, 0);
        b->f32C &= ~0x40u;
        if (Battle_HasRevive(b)) {
            b->f32C |= 0x20;
            Battle_StartRevive(b);
        } else if (func_08838304(b)) {
            b->f32C |= 0x10;
            func_08838358(b);
        } else {
            result = Battle_NextAction(b);
        }
    }
    return result;
}

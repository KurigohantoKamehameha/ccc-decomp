#include "game/battle.h"

extern void Battle_ResolveAction(Battle *);
extern int Battle_UpdateUnitActions(Battle *);
extern int Battle_UpdateExtraAttack(Battle *);
extern int Battle_UpdateSupportAction(Battle *);
extern int Battle_NextAction(Battle *);
extern int Battle_UpdateRevive(Battle *);
extern int Battle_UpdateFoeSkill10(Battle *);
extern int Battle_UpdateExtraSkill(Battle *);
extern void Battle_Finish(Battle *);

int Battle_UpdateAction(Battle *battle)
{
    int result = 0;
    battle->fDC = 5;
    if (battle->f32C & 1) {
        Battle_ResolveAction(battle);
    } else if (battle->f32C & 2) {
        result = Battle_UpdateUnitActions(battle);
    } else if ((battle->f32C & 4) || (battle->f32C & 0x80)) {
        result = Battle_UpdateExtraAttack(battle);
    } else if (battle->f32C & 8) {
        result = Battle_UpdateSupportAction(battle);
    } else if (battle->f32C & 0x10) {
        battle->f32C &= ~0x10;
        result = Battle_NextAction(battle);
    } else if (battle->f32C & 0x20) {
        result = Battle_UpdateRevive(battle);
    } else if (battle->f32C & 0x40) {
        result = Battle_UpdateFoeSkill10(battle);
    } else if (battle->f32C & 0x100) {
        result = Battle_UpdateExtraSkill(battle);
    }
    if (battle->fF0) Battle_Finish(battle);
    return result;
}

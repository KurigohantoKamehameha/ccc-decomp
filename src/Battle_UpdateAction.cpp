#include "game/battle.h"
#include "game/battle_funcs.h"

extern "C" {
int Battle_UpdateAction(Battle *battle)
{
    int result = 0;
    battle->phase = 5;
    if (battle->stateFlags & 1) {
        Battle_ResolveAction(battle);
    } else if (battle->stateFlags & 2) {
        result = Battle_UpdateUnitActions(battle);
    } else if ((battle->stateFlags & 4) || (battle->stateFlags & 0x80)) {
        result = Battle_UpdateExtraAttack((BattleView *)battle);
    } else if (battle->stateFlags & 8) {
        result = Battle_UpdateSupportAction(battle);
    } else if (battle->stateFlags & 0x10) {
        battle->stateFlags &= ~0x10;
        result = Battle_NextAction(battle);
    } else if (battle->stateFlags & 0x20) {
        result = Battle_UpdateRevive(battle);
    } else if (battle->stateFlags & 0x40) {
        result = Battle_UpdateFoeSkill10(battle);
    } else if (battle->stateFlags & 0x100) {
        result = Battle_UpdateExtraSkill(battle);
    }
    if (battle->resultFlags)
        Battle_Finish((int)battle);
    return result;
}
}

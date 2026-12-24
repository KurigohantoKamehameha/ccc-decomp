#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
int Battle_UpdateExtraSkill(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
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

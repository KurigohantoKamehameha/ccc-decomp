#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"

extern "C" {
int Battle_TryChangeCmd(Battle *owner, int action, int *values, int index)
{
    int value = values[index];
    int changed = 1;
    unsigned int slot = index;
    changed = 0;
    if (Battle_RollFoeCmd(owner, action, &value, index)) {
        BattleHud *hud = owner->hud;
        hud->supportMarks[index].on = 1;
        changed = 1;
        hud->supportMarks[index].time = 0;
    }
    values[slot] = value;
    return changed;
}
}

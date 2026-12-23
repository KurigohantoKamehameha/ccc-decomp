#include "game/battle.h"
#include "game/battle_hud.h"

extern int func_08836730(Battle *, int, int *);

int Battle_TryChangeCmd(Battle *owner, int action, int *values, int index)
{
    int value = values[index];
    int changed = 1;
    unsigned int slot = index;
    changed = 0;
    if (func_08836730(owner, action, &value)) {
        BattleHud *hud = owner->hud;
        hud->f8C0[index].on = 1;
        changed = 1;
        hud->f8C0[index].time = 0;
    }
    values[slot] = value;
    return changed;
}

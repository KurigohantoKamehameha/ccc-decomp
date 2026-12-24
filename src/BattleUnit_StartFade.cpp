extern "C" {
#include "game/types.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_StartFade(BattleUnit *unit, unsigned char on, int fadeFrames)
{
    if (on)
        unit->fadeFlags = unit->fadeFlags |= 1;
    else
        unit->fadeFlags = unit->fadeFlags |= 2;
    unit->fadeFrames = fadeFrames;
    unit->fadeFrame = 0;
    unit->fadeKind = 0;
}
}

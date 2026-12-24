#include "game/battle_unit.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_DeleteProp(BattleUnit *unit)
{
    if (unit->prop == 0) {
        return;
    }
    BattleProp_FreeMotions((BattleProp *)unit->prop);
    BattleProp_FreeModel((BattleProp *)unit->prop);
    BattleProp_Dtor((void *)unit->prop, 3);
    unit->prop = 0;
}

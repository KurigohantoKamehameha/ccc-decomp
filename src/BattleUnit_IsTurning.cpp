#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BattleUnit_IsTurning(BattleUnit *unit)
{
    int temp_a1;
    int var_v0;

    temp_a1 = unit->turnMode;
    var_v0 = 0;
    if (((temp_a1 == 2) || (temp_a1 == 3)) && (unit->moveLength > 0)) {
        var_v0 = 1;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif

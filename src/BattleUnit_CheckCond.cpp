#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

struct BattleUnitView : BattleUnit {
    bool has(unsigned int m) { return (condFlags & m) != 0; }
};

int BattleUnit_CheckCond(BattleUnit *battleUnit, int k)
{
    BattleUnitView *unit = (BattleUnitView *)battleUnit;
    int r = 0;
    if (k == 0) {
        r = 1;
    } else if (k == 1 && (unit->condFlags & 1)) {
        r = 1;
    } else if (k == 2 && unit->has(2)) {
        r = 1;
    } else if (k == 3 && unit->has(4)) {
        r = 1;
    } else if (k == 5 && unit->has(0x10)) {
        r = 1;
    } else if (k == 7 && unit->has(0x40)) {
        r = 1;
    }
    return r;
}

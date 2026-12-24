#include "game/battle_unit.h"

extern "C" int BattleProp_FreeMotions(int);
extern "C" int BattleProp_FreeModel(int);
extern "C" int BattleProp_Dtor(int, int);

extern "C" void BattleUnit_DeleteProp(BattleUnit *unit)
{
    if (unit->prop == 0) {
        return;
    }
    BattleProp_FreeMotions(unit->prop);
    BattleProp_FreeModel(unit->prop);
    BattleProp_Dtor(unit->prop, 3);
    unit->prop = 0;
}

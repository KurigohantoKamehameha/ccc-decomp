#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

extern "C" {
void *BattleUnit_GetMasterOrServant(BattleUnit *unit, int i)
{
    int k = (int)unit->actor;
    void *r = 0;
    switch (i) {
    case 0:
        if (!Chara_GetKind((Actor *)k))
            r = unit;
        else
            r = unit->master;
        break;
    case 1:
        if (!Chara_GetKind((Actor *)k))
            r = unit->servant;
        else
            r = unit;
        break;
    }
    return r;
}
}

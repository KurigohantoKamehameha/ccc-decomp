#include "game/battle_unit.h"

int Chara_GetKind(int);

void *BattleUnit_GetMasterOrServant(struct BattleUnit *unit, int i)
{
    int k = unit->actor;
    void *r = 0;
    switch (i) {
    case 0:
        if (!Chara_GetKind(k))
            r = unit;
        else
            r = unit->master;
        break;
    case 1:
        if (!Chara_GetKind(k))
            r = unit->servant;
        else
            r = unit;
        break;
    }
    return r;
}

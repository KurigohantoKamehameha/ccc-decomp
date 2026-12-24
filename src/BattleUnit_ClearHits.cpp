#include "game/battle_unit.h"

extern "C" int List_ClearNoFail_0899EFF8(void *);
extern "C" int List_ClearNoFail_0899FA78(void *);

extern "C" int BattleUnit_ClearHits(BattleUnit *unit)
{
    List_ClearNoFail_0899EFF8(((char *)&unit->pendingEntries));
    int result = List_ClearNoFail_0899FA78(((char *)&unit->messages));
    return result;
}

#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/list_funcs.h"

void BattleUnit_ClearHits(BattleUnit *unit)
{
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
}

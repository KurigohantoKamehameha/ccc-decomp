#include "game/battle_unit.h"

extern "C" int List_ClearNoFail_0899EFF8(void *);
extern "C" int List_ClearNoFail_0899FA78(void *);
extern "C" int BattleUnit_ClearHits(BattleUnit *p0){ List_ClearNoFail_0899EFF8(((char *)&p0->pendingEntries)); int r1 = List_ClearNoFail_0899FA78(((char *)&p0->messages)); return r1; }

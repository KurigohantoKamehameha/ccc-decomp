#include "game/unit_events.h"

extern "C" void BattleUnit_StartFreeze(BattleUnit *, int, int);
extern "C" int BattleUnit_RunFreezeEvents(BattleUnit *s){ if (s->events11E8.size()) { List<UnitEvent11E8>::iterator it; it = s->events11E8.begin(); while (it != s->events11E8.end()) { if ((*it).frame == s->frame) { UnitEvent11E8 e = *it; BattleUnit_StartFreeze(s, e.b, e.cond); it = s->events11E8.erase(it); } else ++it; } } return 0; }

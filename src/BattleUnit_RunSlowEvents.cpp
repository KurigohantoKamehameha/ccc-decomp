#include "game/unit_events.h"

extern "C" void BattleUnit_StartSlow(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunSlowEvents(BattleUnit *s){ if (s->events11EC.size()) { List<UnitEvent11EC>::iterator it; it = s->events11EC.begin(); while (it != s->events11EC.end()) { if ((*it).frame == s->frame) { UnitEvent11EC e = *it; BattleUnit_StartSlow(s, e.a, e.b, e.cond); it = s->events11EC.erase(it); } else { ++it; } } } return 0; }

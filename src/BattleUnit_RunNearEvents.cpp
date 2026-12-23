#include "game/unit_events.h"

extern "C" void BattleUnit_SetNear(BattleUnit *, int, float);
extern "C" int BattleUnit_RunNearEvents(BattleUnit *s){ if (s->events11FC.size()) { List<UnitEvent11FC>::iterator it; it = s->events11FC.begin(); while (it != s->events11FC.end()) { if ((*it).frame == s->frame) { UnitEvent11FC e = *it; BattleUnit_SetNear(s, e.cond, e.f); it = s->events11FC.erase(it); } else ++it; } } return 0; }

#include "game/unit_events.h"

extern "C" void BattleUnit_SetZoom(BattleUnit *, int, int, int, float);
extern "C" int BattleUnit_RunZoomEvents(BattleUnit *s){ if (s->events1234.size()) { List<UnitEvent1234>::iterator it; it = s->events1234.begin(); while (it != s->events1234.end()) { if ((*it).frame == s->frame) { UnitEvent1234 e = *it; BattleUnit_SetZoom(s, e.a, e.c, e.cond, e.f); it = s->events1234.erase(it); } else ++it; } } return 0; }

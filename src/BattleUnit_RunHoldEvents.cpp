#include "game/unit_events.h"

extern "C" void BattleUnit_Hold(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunHoldEvents(BattleUnit *s){ if (s->events1220.size()) { List<UnitEvent1220>::iterator it; it = s->events1220.begin(); while (it != s->events1220.end()) { if ((*it).frame == s->frame) { UnitEvent1220 e = *it; BattleUnit_Hold(s, e.a, e.b, e.cond); it = s->events1220.erase(it); } else ++it; } } return 0; }

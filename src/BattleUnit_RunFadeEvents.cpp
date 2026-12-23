#include "game/unit_events.h"

extern "C" void BattleUnit_FadeIf(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunFadeEvents(BattleUnit *s){ if (s->events1228.size()) { List<UnitEvent1228>::iterator it; it = s->events1228.begin(); while (it != s->events1228.end()) { if ((*it).frame == s->frame) { UnitEvent1228 e = *it; BattleUnit_FadeIf(s, e.a, e.b, e.cond); it = s->events1228.erase(it); } else ++it; } } return 0; }

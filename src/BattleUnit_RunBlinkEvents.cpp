#include "game/unit_events.h"

extern "C" void BattleUnit_SetBlinkMode(BattleUnit *, int, int);
extern "C" int BattleUnit_RunBlinkEvents(BattleUnit *s){ if (s->events1210.size()) { List<UnitEvent1210>::iterator it; it = s->events1210.begin(); while (it != s->events1210.end()) { if ((*it).frame == s->frame) { UnitEvent1210 e = *it; BattleUnit_SetBlinkMode(s, e.b, e.cond); it = s->events1210.erase(it); } else ++it; } } return 0; }

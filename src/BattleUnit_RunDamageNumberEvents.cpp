#include "game/unit_events.h"

extern "C" void BattleUnit_ShowDamageNumber(BattleUnit *, int, int, int, int);
extern "C" int BattleUnit_RunDamageNumberEvents(BattleUnit *s){ if (s->events1214.size()) { List<UnitEvent1214>::iterator it; it = s->events1214.begin(); while (it != s->events1214.end()) { if ((*it).frame == s->frame) { UnitEvent1214 e = *it; BattleUnit_ShowDamageNumber(s, e.a, e.b, e.c, e.cond); it = s->events1214.erase(it); } else ++it; } } return 0; }

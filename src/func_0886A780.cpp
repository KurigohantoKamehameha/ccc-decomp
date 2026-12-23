#include "game/unit_events.h"

extern "C" void func_0886A8F4(BattleUnit *, int, int, int);
extern "C" int func_0886A780(BattleUnit *s){ if (s->events1228.size()) { List<UnitEvent1228>::iterator it; it = s->events1228.begin(); while (it != s->events1228.end()) { if ((*it).frame == s->frame) { UnitEvent1228 e = *it; func_0886A8F4(s, e.a, e.b, e.cond); it = s->events1228.erase(it); } else ++it; } } return 0; }

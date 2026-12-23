#include "game/unit_events.h"

extern "C" void func_0886A2D0(BattleUnit *, int, int, int);
extern "C" int func_0886A15C(BattleUnit *s){ if (s->events1220.size()) { List<UnitEvent1220>::iterator it; it = s->events1220.begin(); while (it != s->events1220.end()) { if ((*it).frame == s->frame) { UnitEvent1220 e = *it; func_0886A2D0(s, e.a, e.b, e.cond); it = s->events1220.erase(it); } else ++it; } } return 0; }

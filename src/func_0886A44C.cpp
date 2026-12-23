#include "game/unit_events.h"

extern "C" void func_0886A5C0(BattleUnit *, int, int, int);
extern "C" int func_0886A44C(BattleUnit *s){ if (s->events1224.size()) { List<UnitEvent1224>::iterator it; it = s->events1224.begin(); while (it != s->events1224.end()) { if ((*it).frame == s->frame) { UnitEvent1224 e = *it; func_0886A5C0(s, e.a, e.c, 0); it = s->events1224.erase(it); } else ++it; } } return 0; }

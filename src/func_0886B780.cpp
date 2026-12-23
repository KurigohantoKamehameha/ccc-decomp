#include "game/unit_events.h"

extern "C" void func_0886B900(BattleUnit *, int, int, int, int);
extern "C" int func_0886B780(BattleUnit *s){ if (s->events1238.size()) { List<UnitEvent1238>::iterator it; it = s->events1238.begin(); while (it != s->events1238.end()) { if ((*it).frame == s->frame) { UnitEvent1238 e = *it; func_0886B900(s, e.a, e.b, e.c, e.cond); it = s->events1238.erase(it); } else ++it; } } return 0; }

#include "game/unit_events.h"

extern "C" void func_08869624(BattleUnit *, int, int, int, int);
extern "C" int func_088694A4(BattleUnit *s){ if (s->events1214.size()) { List<UnitEvent1214>::iterator it; it = s->events1214.begin(); while (it != s->events1214.end()) { if ((*it).frame == s->frame) { UnitEvent1214 e = *it; func_08869624(s, e.a, e.b, e.c, e.cond); it = s->events1214.erase(it); } else ++it; } } return 0; }

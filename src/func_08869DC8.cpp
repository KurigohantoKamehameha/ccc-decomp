#include "game/unit_events.h"

extern "C" void func_08869F48(BattleUnit *, int, int, int, int, int);
extern "C" int func_08869DC8(BattleUnit *s){ if (s->events121C.size()) { List<UnitEvent121C>::iterator it; it = s->events121C.begin(); while (it != s->events121C.end()) { if ((*it).frame == s->frame) { UnitEvent121C e = *it; func_08869F48(s, e.a, e.b, e.c, e.d, e.cond); it = s->events121C.erase(it); } else ++it; } } return 0; }

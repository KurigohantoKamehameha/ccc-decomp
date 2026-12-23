#include "game/unit_events.h"

extern "C" void func_0886AB4C(BattleUnit *, int, int);
extern "C" int func_0886A9E4(BattleUnit *s){ if (s->events122C.size()) { List<UnitEvent122C>::iterator it; it = s->events122C.begin(); while (it != s->events122C.end()) { if ((*it).frame == s->frame) { UnitEvent122C e = *it; func_0886AB4C(s, e.b, e.cond); it = s->events122C.erase(it); } else ++it; } } return 0; }

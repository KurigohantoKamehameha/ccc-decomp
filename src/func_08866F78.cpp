#include "game/unit_events.h"

extern "C" void func_08867108(BattleUnit *, int, int, int, float, float);
extern "C" int func_08866F78(BattleUnit *s){ if (s->events11DC.size()) { List<UnitEvent11DC>::iterator it; it = s->events11DC.begin(); while (it != s->events11DC.end()) { if ((*it).frame == s->frame) { UnitEvent11DC e = *it; func_08867108(s, e.a, e.b, e.cond, e.x, e.y); it = s->events11DC.erase(it); } else ++it; } } return 0; }

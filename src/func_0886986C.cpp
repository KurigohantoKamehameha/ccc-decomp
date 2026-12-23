#include "game/unit_events.h"

extern "C" void func_088699D4(BattleUnit *, int, int);
extern "C" int func_0886986C(BattleUnit *s){ if (s->events1218.size()) { List<UnitEvent1218>::iterator it; it = s->events1218.begin(); while (it != s->events1218.end()) { if ((*it).frame == s->frame) { UnitEvent1218 e = *it; func_088699D4(s, e.b, e.cond); it = s->events1218.erase(it); } else ++it; } } return 0; }

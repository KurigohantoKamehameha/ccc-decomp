#include "game/unit_events.h"

extern "C" void func_088689BC(BattleUnit *, int, float);
extern "C" int func_08868850(BattleUnit *s){ if (s->events1200.size()) { List<UnitEvent1200>::iterator it; it = s->events1200.begin(); while (it != s->events1200.end()) { if ((*it).frame == s->frame) { UnitEvent1200 e = *it; func_088689BC(s, e.cond, e.f); it = s->events1200.erase(it); } else ++it; } } return 0; }

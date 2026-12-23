#include "game/unit_events.h"

extern "C" void func_08868498(BattleUnit *, int, int, float);
extern "C" int func_08868324(BattleUnit *s){ if (s->events11F8.size()) { List<UnitEvent11F8>::iterator it; it = s->events11F8.begin(); while (it != s->events11F8.end()) { if ((*it).frame == s->frame) { UnitEvent11F8 e = *it; func_08868498(s, e.b, e.cond, e.f); it = s->events11F8.erase(it); } else ++it; } } return 0; }

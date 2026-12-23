#include "game/unit_events.h"

extern "C" void func_088681C0(BattleUnit *, int, int, float);
extern "C" int func_0886804C(BattleUnit *s){ if (s->events11F4.size()) { List<UnitEvent11F4>::iterator it; it = s->events11F4.begin(); while (it != s->events11F4.end()) { if ((*it).frame == s->frame) { UnitEvent11F4 e = *it; func_088681C0(s, e.b, e.cond, e.f); it = s->events11F4.erase(it); } else ++it; } } return 0; }

#include "game/unit_events.h"

extern "C" void func_08868758(BattleUnit *, int, float);
extern "C" int func_088685EC(BattleUnit *s){ if (s->events11FC.size()) { List<UnitEvent11FC>::iterator it; it = s->events11FC.begin(); while (it != s->events11FC.end()) { if ((*it).frame == s->frame) { UnitEvent11FC e = *it; func_08868758(s, e.cond, e.f); it = s->events11FC.erase(it); } else ++it; } } return 0; }

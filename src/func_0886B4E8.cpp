#include "game/unit_events.h"

extern "C" void func_0886B664(BattleUnit *, int, int, int, float);
extern "C" int func_0886B4E8(BattleUnit *s){ if (s->events1234.size()) { List<UnitEvent1234>::iterator it; it = s->events1234.begin(); while (it != s->events1234.end()) { if ((*it).frame == s->frame) { UnitEvent1234 e = *it; func_0886B664(s, e.a, e.c, e.cond, e.f); it = s->events1234.erase(it); } else ++it; } } return 0; }

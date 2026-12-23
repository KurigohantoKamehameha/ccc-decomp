#include "game/unit_events.h"

extern "C" void func_0886BB80(BattleUnit *, int, int, int, int, int);
extern "C" int func_0886BA10(BattleUnit *s){ if (s->events123C.size()) { List<UnitEvent123C>::iterator it = s->events123C.begin(); while (it != s->events123C.end()) { if ((*it).frame == s->frame) { UnitEvent123C e = *it; func_0886BB80(s, e.a, e.b, e.c, e.d, e.cond); it = s->events123C.erase(it); } else ++it; } } return 0; }

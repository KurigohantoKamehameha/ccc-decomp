#include "game/unit_events.h"

extern "C" void func_088676D4(BattleUnit *, int, int);
extern "C" int func_0886756C(BattleUnit *s){ if (s->events11E8.size()) { List<UnitEvent11E8>::iterator it; it = s->events11E8.begin(); while (it != s->events11E8.end()) { if ((*it).frame == s->frame) { UnitEvent11E8 e = *it; func_088676D4(s, e.b, e.cond); it = s->events11E8.erase(it); } else ++it; } } return 0; }

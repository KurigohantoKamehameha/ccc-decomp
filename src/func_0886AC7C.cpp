#include "game/unit_events.h"

extern "C" void func_0886AE1C(BattleUnit *, int, int, int, float, float, float);
extern "C" int func_0886AC7C(BattleUnit *s){ if (s->moveEvents.size()) { List<UnitMoveEvent>::iterator it; it = s->moveEvents.begin(); while (it != s->moveEvents.end()) { if ((*it).frame == s->frame) { UnitMoveEvent e = *it; func_0886AE1C(s, e.a, e.b, e.cond, e.x, e.y, e.z); it = s->moveEvents.erase(it); } else ++it; } } return 0; }

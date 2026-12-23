#include "game/unit_events.h"

extern "C" void BattleUnit_StartRoll(BattleUnit *, int, int, float);
extern "C" int BattleUnit_RunRollEvents(BattleUnit *s){ if (s->events11F4.size()) { List<UnitEvent11F4>::iterator it; it = s->events11F4.begin(); while (it != s->events11F4.end()) { if ((*it).frame == s->frame) { UnitEvent11F4 e = *it; BattleUnit_StartRoll(s, e.b, e.cond, e.f); it = s->events11F4.erase(it); } else ++it; } } return 0; }

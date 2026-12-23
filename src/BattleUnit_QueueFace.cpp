#include "game/unit_events.h"

extern "C" void BattleUnit_QueueFace(BattleUnit *s, int a, int b, int c){ if (a < 0 || b < 0) return; UnitEvent120C it; it.frame = a; it.b = b; it.cond = c; s->events120C.push_back(it); }

#include "game/unit_events.h"

extern "C" void BattleUnit_QueueHold(BattleUnit *s, int a, int b, int c, int d){ if (a < 0) return; UnitEvent1220 it; it.frame = a; it.a = b; it.b = c; it.cond = d; s->events1220.push_back(it); }

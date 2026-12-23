#include "game/unit_events.h"

extern "C" void BattleUnit_QueueBlink(BattleUnit *s, int a, int b, int c){ if (a < 0 || b < 0) return; UnitEvent1210 it; it.frame = a; it.b = b; it.cond = c; s->events1210.push_back(it); }

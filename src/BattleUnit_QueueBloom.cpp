#include "game/unit_events.h"

extern "C" void BattleUnit_QueueBloom(BattleUnit *s, int a, int b, int c, int d, int e, int g){ if (a < 0) return; UnitEvent123C it; it.frame = a; it.a = b; it.b = c; it.c = d; it.d = e; it.cond = g; s->events123C.push_back(it); }

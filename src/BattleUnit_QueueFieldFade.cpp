#include "game/unit_events.h"

extern "C" void BattleUnit_QueueFieldFade(BattleUnit *s, int a, int b, int c, int d){ if (a < 0) return; UnitEvent1224 it; it.frame = a; it.a = b; it.b = c; it.c = d; s->events1224.push_back(it); }

#include "game/unit_events.h"

extern "C" void BattleUnit_QueueDamageNumber(BattleUnit *s, int a, int b, int c, int d, int e){ if (a < 0 || b < 0) return; UnitEvent1214 it; it.frame = a; it.a = b; it.b = c; it.c = d; it.cond = e; s->events1214.push_back(it); }

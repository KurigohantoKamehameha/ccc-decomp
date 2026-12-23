#include "game/unit_events.h"

extern "C" void func_0886A6D4(BattleUnit *s, int a, int b, int c, int d){ if (a < 0) return; UnitEvent1228 it; it.frame = a; it.a = b; it.b = c; it.cond = d; s->events1228.push_back(it); }

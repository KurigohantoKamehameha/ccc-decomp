#include "game/unit_events.h"

extern "C" void func_0886A950(BattleUnit *s, int a, int b, int c){ if (a < 0) return; UnitEvent122C it; it.frame = a; it.b = b; it.cond = c; s->events122C.push_back(it); }

#include "game/unit_events.h"

extern "C" void func_08868A08(BattleUnit *s, int a, int b, int c, int d){ if (a < 0 || b < 0 || c < 0) return; UnitHandEvent it; it.frame = a; it.a = b; it.b = c; it.cond = d; s->handEvents.push_back(it); }

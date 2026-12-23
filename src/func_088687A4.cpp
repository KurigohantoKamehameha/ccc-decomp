#include "game/unit_events.h"

extern "C" void func_088687A4(BattleUnit *s, int a, float f, int c){ if (a < 0 || f < 0.0f) return; UnitEvent1200 it; it.frame = a; it.f = f; it.cond = c; s->events1200.push_back(it); }

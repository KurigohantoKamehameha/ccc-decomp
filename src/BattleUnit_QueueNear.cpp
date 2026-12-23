#include "game/unit_events.h"

extern "C" void BattleUnit_QueueNear(BattleUnit *s, int a, float f, int c){ if (a < 0 || f < 0.0f) return; UnitEvent11FC it; it.frame = a; it.f = f; it.cond = c; s->events11FC.push_back(it); }

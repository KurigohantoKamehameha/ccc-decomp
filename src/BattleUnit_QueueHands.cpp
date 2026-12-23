#include "game/unit_events.h"

extern "C" void BattleUnit_QueueHands(BattleUnit *s, int a, int b, int c, int d){ if (a < 0 || b < 0 || c < 0) return; UnitHandEvent it; it.frame = a; it.a = b; it.b = c; it.cond = d; s->handEvents.push_back(it); }

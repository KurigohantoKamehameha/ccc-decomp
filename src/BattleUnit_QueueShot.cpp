#include "game/unit_events.h"

extern "C" void BattleUnit_QueueShot(BattleUnit *s, int a, int b, int c, int d, int e){ if (a < 0 || c < 0) return; UnitCameraEvent it; it.frame = a; it.a = b; it.b = c; it.c = d; it.cond = e; s->cameraEvents.push_back(it); }

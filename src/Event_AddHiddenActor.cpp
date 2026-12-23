#include "game/event.h"

struct S2;

struct S2 { char pad0[0xC]; int fC; };
extern "C" void Event_AddHiddenActor(Event* p0, S2* p1){ if ((p0->fD8 < 20) == 0) { return; } p0->f88[p0->fD8] = p1->fC; p0->fD8 = (p0->fD8 + 1); return; }

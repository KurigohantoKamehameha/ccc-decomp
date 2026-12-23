#include "game/mob_layout.h"

struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };

extern "C" void Mob_GetPartPos(MobLayout* g, int i, float* out){ E* e = &((E *)g->parts)[i]; out[0] = e->v[0]; out[1] = e->v[1]; out[2] = e->v[2]; }

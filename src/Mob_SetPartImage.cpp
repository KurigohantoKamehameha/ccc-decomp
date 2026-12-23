#include "game/mob_layout.h"

struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };

extern "C" void Mob_SetPartImage(MobLayout* g, int idx, int k, int v){ if (g && ((El *)g->parts) && idx >= 0 && idx < g->count) { El* e = &((El *)g->parts)[idx]; if (e->flags & 1) { int n = k * 3 + 2; e->f1C[n] = v; } } }

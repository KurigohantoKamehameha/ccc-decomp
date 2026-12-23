#include "game/mob_layout.h"

struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };

extern "C" void Mob_RestorePriorities(MobLayout* g){ int i; for (i = 0; i < g->count; i++) { El* e = &((El *)g->parts)[i]; e->f10 = -e->f10; e->f10--; } }

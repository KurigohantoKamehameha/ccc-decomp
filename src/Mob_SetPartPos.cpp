#include "game/mob_layout.h"

struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };

extern "C" void Mob_SetPartPos(MobLayout* g, int idx, const float* v){ if (g && ((El *)g->parts) && idx >= 0 && v) { El* e = &((El *)g->parts)[idx]; e->f1D0[0] = v[0]; e->f1D0[1] = v[1]; e->f1D0[2] = v[2]; } }

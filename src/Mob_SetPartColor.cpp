#include "game/mob_layout.h"

struct S4 { int v; };
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };

extern "C" void Mob_SetPartColor(MobLayout* g, int idx, S4 v){ if (g && ((El *)g->parts) && idx >= 0 && idx < g->count) { El* e = &((El *)g->parts)[idx]; e->f184 = v; } }

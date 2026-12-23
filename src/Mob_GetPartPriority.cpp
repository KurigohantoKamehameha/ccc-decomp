#include "game/mob_layout.h"

struct E { char pad[0x10]; int f10; char pad2[0x1CC]; };

extern "C" int Mob_GetPartPriority(MobLayout* g, int i){ if (!g || !((E *)g->parts) || i < 0) return -1; return ((E *)g->parts)[i].f10; }

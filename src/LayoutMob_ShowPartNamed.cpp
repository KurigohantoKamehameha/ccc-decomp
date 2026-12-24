#include "game/mob.h"

struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };

extern "C" int LayoutMob_FindPart(Mob*, int);
extern "C" void LayoutMob_ShowPart(Mob*, int, unsigned char);
extern "C" void LayoutMob_ShowPartNamed(Mob *mob, int id, unsigned char on)
{
    LayoutMob_ShowPart(mob, LayoutMob_FindPart(mob, id), on);
}

#include "game/mob_layout.h"
struct B { int a, b, f8; }; struct A { int a; B* b; };
extern "C" int Mob_GetLength(MobLayout* m){ if (((A *)m->owner)) return ((A *)m->owner)->b->f8 + m->f30; return 0; }

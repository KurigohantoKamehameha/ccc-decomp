#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O { float f0, f4; int f8, fC; float f10, f14; int f18, f1C; int f20; int f24; int f28; int f2C; float f30; int f34; int f38; int f3C; int f40; void *f44; };
extern char Surface_vtable[1];
struct O *Surface_CtorWithImage(struct O *o, struct Vec2 *p, int a, int b, int c, int d)
{
    o->f44 = Surface_vtable;
    o->f0 = p->x;
    o->f4 = p->y;
    o->f10 = 1.0f;
    o->f14 = 1.0f;
    o->f20 = b;
    o->f28 = c;
    o->f30 = 0.0f;
    o->f34 = 0;
    o->f38 = d;
    o->f3C = 0;
    o->f40 = 0;
    Surface_SetResource(o, a);
    return o;
}

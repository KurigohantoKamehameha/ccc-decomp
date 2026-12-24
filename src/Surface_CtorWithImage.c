#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O { float f0, f4; int f8, fC; float f10, f14; int f18, f1C; int f20; int f24; int f28; int f2C; float f30; int f34; int f38; int f3C; int f40; void *f44; };
extern char Surface_vtable[1];
struct O *Surface_CtorWithImage(struct O *surface, struct Vec2 *p, int id, int b, int c, int d)
{
    surface->f44 = Surface_vtable;
    surface->f0 = p->x;
    surface->f4 = p->y;
    surface->f10 = 1.0f;
    surface->f14 = 1.0f;
    surface->f20 = b;
    surface->f28 = c;
    surface->f30 = 0.0f;
    surface->f34 = 0;
    surface->f38 = d;
    surface->f3C = 0;
    surface->f40 = 0;
    Surface_SetResource(surface, id);
    return surface;
}

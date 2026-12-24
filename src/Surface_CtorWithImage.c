#include "game/panel_surface.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O {
    float f0, f4;
    int f8, fC;
    float f10, f14;
    int f18, f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    float f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    void *f44;
};

extern char Surface_vtable[1];

struct O *Surface_CtorWithImage(Surface *surface, struct Vec2 *p, int id, int color, int priority, int enabled)
{
    surface->vtable = Surface_vtable;
    surface->pos.x = p->x;
    surface->pos.y = p->y;
    surface->scaleX = 1.0f;
    surface->scaleY = 1.0f;
    surface->color = color;
    surface->priority = priority;
    surface->f30 = 0.0f;
    surface->flags = 0;
    surface->enabled = enabled;
    surface->width = 0;
    surface->height = 0;
    Surface_SetResource(surface, id);
    return surface;
}

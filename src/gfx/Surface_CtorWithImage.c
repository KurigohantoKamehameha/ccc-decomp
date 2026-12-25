#include "game/panel_surface.h"
#include "game/vec.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"

Surface *Surface_CtorWithImage(Surface *surface, struct Vec2 *p, int id, int color, int priority, int enabled)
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

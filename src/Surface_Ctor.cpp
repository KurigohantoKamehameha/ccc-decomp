#include "game/panel_surface.h"

extern "C" {
extern void *Surface_vtable;
void Surface_SetResource(Surface *, int);
}

extern "C" Surface *Surface_Ctor(Surface *surface)
{
    surface->vtable = &Surface_vtable;
    surface->pos.x = 0.0f;
    surface->pos.y = 0.0f;
    surface->scaleX = 1.0f;
    surface->scaleY = 1.0f;
    surface->color = -1;
    surface->layer = 0;
    surface->priority = 0;
    surface->f30 = 0.0f;
    surface->flags = 0;
    surface->enabled = 0;
    surface->width = 0;
    surface->height = 0;
    Surface_SetResource(surface, -1);
    return surface;
}

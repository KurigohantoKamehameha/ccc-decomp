#include "game/panel_surface.h"
#include "game/surface_funcs.h"

void Surface_NegatePriority(Surface *surface)
{
    if (!((surface->priority < 14) != 0)) {
        Surface_FlipPriority(surface, (surface->priority + 1), (surface->priority < 14));
        return;
    }
    surface->priority = (-(surface->priority + 1));
}

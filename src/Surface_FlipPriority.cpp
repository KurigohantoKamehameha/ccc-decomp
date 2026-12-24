#include "game/panel_surface.h"
#include "game/surface_funcs.h"

void Surface_FlipPriority(Surface *surface, int arg1, int arg2)
{
    surface->priority = (-surface->priority);
}

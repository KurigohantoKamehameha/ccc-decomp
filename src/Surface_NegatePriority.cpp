#include "game/panel_surface.h"

extern "C" int Surface_FlipPriority(Surface *, int, int);

extern "C" void Surface_NegatePriority(Surface *surface)
{
    if (!((surface->priority < 14) != 0)) {
        Surface_FlipPriority(surface, (surface->priority + 1), (surface->priority < 14));
        return;
    }
    surface->priority = (-(surface->priority + 1));
}

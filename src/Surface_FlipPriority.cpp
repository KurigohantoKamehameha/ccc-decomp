#include "game/panel_surface.h"

extern "C" void Surface_FlipPriority(Surface *surface)
{
    surface->priority = (-surface->priority);
}

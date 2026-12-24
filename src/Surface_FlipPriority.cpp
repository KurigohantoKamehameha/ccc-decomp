#include "game/panel_surface.h"

extern "C" void Surface_FlipPriority(Surface *surface, int arg1, int arg2)
{
    surface->priority = (-surface->priority);
}

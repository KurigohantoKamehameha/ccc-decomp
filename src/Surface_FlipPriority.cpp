#include "game/panel_surface.h"

extern "C" void Surface_FlipPriority(Surface* p0){ p0->priority = (-p0->priority); }

#include "game/panel_surface.h"

extern "C" int Surface_FlipPriority(Surface*, int, int);
extern "C" void Surface_NegatePriority(Surface* p0){ if (!((p0->priority < 14) != 0)) { Surface_FlipPriority(p0, (p0->priority + 1), (p0->priority < 14)); return; } p0->priority = (-(p0->priority + 1)); return; }

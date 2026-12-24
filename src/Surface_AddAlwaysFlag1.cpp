#include "game/surface_funcs.h"
#include "game/surface_globals.h"

void Surface_AddAlwaysFlag1(void)
{
    g_SurfaceFlagsAlways = (g_SurfaceFlagsAlways | 1);
}

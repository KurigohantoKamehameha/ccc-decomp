#include "game/surface_funcs.h"

extern "C" int g_SurfaceFlagsAlways;

void Surface_AddAlwaysFlag1(void)
{
    g_SurfaceFlagsAlways = (g_SurfaceFlagsAlways | 1);
}

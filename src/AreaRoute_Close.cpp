#include "game/area_route_funcs.h"

struct S1 {
    char pad0[0x50];
    int f50;
};

extern "C" S1 *g_AreaRoute;

void AreaRoute_Close(void)
{
    if (g_AreaRoute == 0) {
        return;
    }
    g_AreaRoute->f50 = 0xC;
}

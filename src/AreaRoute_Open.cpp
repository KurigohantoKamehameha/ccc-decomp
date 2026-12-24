#include "game/area_route_funcs.h"
#include "game/mem_funcs.h"
#include "game/area_route_globals.h"

void AreaRoute_Open(void)
{
    if (g_AreaRoute != 0) {
        return;
    }
    int result = (int)Mem_New(0x54);
    if (result == 0) {
        return;
    }
    AreaRoute_Ctor((AreaRoute *)result);
}

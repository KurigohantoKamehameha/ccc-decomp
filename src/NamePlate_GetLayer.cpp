#include "game/mob_layout.h"
#include "game/layout_res_funcs.h"
#include "game/name_plate_funcs.h"

extern "C" int g_NamePlateLayer;

int NamePlate_GetLayer(int arg0, int arg1, int arg2, int arg3)
{
    if (g_NamePlateLayer >= 0) {
        return g_NamePlateLayer;
    }
    MobLayout *r0 = (MobLayout *)LayoutRes_Get(0x20, 0x1);
    return r0->layer;
}

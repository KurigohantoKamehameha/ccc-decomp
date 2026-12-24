#include "game/mob_layout.h"

extern "C" int g_NamePlateLayer;
extern "C" MobLayout *LayoutRes_Get(int, int);

extern "C" int NamePlate_GetLayer(int arg0, int arg1, int arg2, int arg3)
{
    if (g_NamePlateLayer >= 0) {
        return g_NamePlateLayer;
    }
    MobLayout *r0 = LayoutRes_Get(0x20, 0x1);
    return r0->layer;
}

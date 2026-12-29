#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_layout.h"
#include "game/name_plate_funcs.h"
#include "game/name_plate_globals.h"
#include "game/named_id.h"

extern "C" {
extern NamedId g_NamePlateIcons[0x26];
}

void NamePlate_SetLayer(int layer)
{
    MobLayout *layout;
    g_NamePlateLayer = layer;
    if (layer <= 0) {
        ((MobLayout *)LayoutRes_Get(0x20, 1))->layer = 0;
        layout = (MobLayout *)LayoutRes_Get(0x23, 0);
        if (layout)
            layout->layer = 0;
    } else {
        ((MobLayout *)LayoutRes_Get(0x20, 1))->layer = layer;
        layout = (MobLayout *)LayoutRes_Get(0x23, 1);
        if (layout)
            layout->layer = layer;
    }
}

int NamePlate_GetLayer(void)
{
    if (g_NamePlateLayer >= 0) {
        return g_NamePlateLayer;
    }
    MobLayout *r0 = (MobLayout *)LayoutRes_Get(0x20, 0x1);
    return r0->layer;
}

int NamePlate_FindIconId(const char *name)
{
    int r = -1;
    unsigned int i;
    for (i = 0; i < 0x26; i++) {
        if (strcmp(g_NamePlateIcons[i].name, name) == 0) {
            r = g_NamePlateIcons[i].id;
            break;
        }
    }
    return r;
}

#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_layout.h"
#include "game/name_plate_funcs.h"
#include "game/name_plate_globals.h"
#include "game/named_id.h"

extern "C" {
extern NamedId D_08A1F504[0x26];
}

void NamePlate_SetLayer(int param_1)
{
    int iVar1;
    g_NamePlateLayer = param_1;
    if (param_1 <= (1 - 1)) {
        iVar1 = (int)LayoutRes_Get(0x20, 1);
        *((unsigned int *)(iVar1 + 0xd0)) = 0;
        iVar1 = (int)LayoutRes_Get(0x23, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
    } else {
        iVar1 = (int)LayoutRes_Get(0x20, 1);
        *((int *)(iVar1 + 0xd0)) = param_1;
        iVar1 = (int)LayoutRes_Get(0x23, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
    }
    return;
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
        if (strcmp(D_08A1F504[i].name, name) == 0) {
            r = D_08A1F504[i].id;
            break;
        }
    }
    return r;
}

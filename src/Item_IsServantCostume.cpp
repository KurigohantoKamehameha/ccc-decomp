#include "game/item_funcs.h"

extern "C" {
extern int g_ServantCostumes0;
extern int g_ServantCostumes1;
extern int g_ServantCostumes2;
extern int g_ServantCostumes3;

unsigned int Item_IsServantCostume(int param_1, unsigned int param_2, int param_3)
{
    unsigned int *puVar1;
    unsigned int uVar2;

    param_2 = param_1 << 0x10 | param_2;
    if (param_3 == 0x11) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes0;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x12) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes1;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x13) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes2;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x14) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes3;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    }
    return 0;
}
}
